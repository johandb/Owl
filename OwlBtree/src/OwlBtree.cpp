#include <algorithm>
#include <iostream>
#include <vector>

#include <OwlBtree.h>

namespace
{
	std::FILE* openBinaryFile(const char* path, const char* mode)
	{
#ifdef _MSC_VER
		std::FILE* file = nullptr;
		if (fopen_s(&file, path, mode) != 0)
		{
			return nullptr;
		}
		return file;
#else
		return std::fopen(path, mode);
#endif
	}
}

OwlBTree::OwlBTree() = default;

OwlBTree::~OwlBTree() { close(); }

void OwlBTree::setStatus(const std::string& s) { file_status_ = s.substr(0, 2); }

void OwlBTree::readPage(uint64_t offset, uint8_t* buf) const
{
	std::fseek(fp_, static_cast<long>(offset), SEEK_SET);
	size_t r = std::fread(buf, 1, PAGE_SIZE, fp_);
	if (r < PAGE_SIZE)
	{
		std::memset(buf + r, 0, PAGE_SIZE - r);
	}
}

void OwlBTree::writePage(uint64_t offset, const uint8_t* buf)
{
	std::fseek(fp_, static_cast<long>(offset), SEEK_SET);
	std::fwrite(buf, 1, PAGE_SIZE, fp_);
	std::fflush(fp_);
}

uint64_t OwlBTree::allocPage()
{
	std::fseek(fp_, 0, SEEK_END);
	uint64_t offset = static_cast<uint64_t>(std::ftell(fp_));
	uint8_t zero[PAGE_SIZE] = { 0 };
	std::fwrite(zero, 1, PAGE_SIZE, fp_);
	return offset;
}

void OwlBTree::saveHeader()
{
	uint8_t buf[PAGE_SIZE] = { 0 };
	std::memcpy(buf, &hdr_, sizeof(BTreeHeader));
	writePage(0, buf);
}

bool OwlBTree::nodeIsLeaf(const uint8_t* p) { return p[0] != 0; }
void OwlBTree::nodeSetLeaf(uint8_t* p, bool leaf) { p[0] = leaf ? 1 : 0; }

uint16_t OwlBTree::nodeNumKeys(const uint8_t* p)
{
	uint16_t n;
	std::memcpy(&n, p + 2, 2);
	return n;
}
void OwlBTree::nodeSetNumKeys(uint8_t* p, uint16_t n) { std::memcpy(p + 2, &n, 2); }

uint64_t OwlBTree::nodeNextLeaf(const uint8_t* p)
{
	uint64_t nxt;
	std::memcpy(&nxt, p + 8, 8);
	return nxt;
}
void OwlBTree::nodeSetNextLeaf(uint8_t* p, uint64_t nxt) { std::memcpy(p + 8, &nxt, 8); }

uint64_t OwlBTree::nodePrevLeaf(const uint8_t* p)
{
	uint64_t prv;
	std::memcpy(&prv, p + 16, 8);
	return prv;
}
void OwlBTree::nodeSetPrevLeaf(uint8_t* p, uint64_t prv) { std::memcpy(p + 16, &prv, 8); }

uint8_t* OwlBTree::leafEntryPtr(uint8_t* p, uint16_t idx, uint32_t klen, uint32_t rlen)
{
	return p + NODE_HEADER_SIZE + idx * (klen + rlen);
}

uint64_t OwlBTree::internalGetChild(const uint8_t* p, uint16_t idx, uint32_t klen)
{
	uint64_t child;
	size_t off = NODE_HEADER_SIZE + idx * (8 + klen);
	std::memcpy(&child, p + off, 8);
	return child;
}

void OwlBTree::internalSetChild(uint8_t* p, uint16_t idx, uint32_t klen, uint64_t child)
{
	size_t off = NODE_HEADER_SIZE + idx * (8 + klen);
	std::memcpy(p + off, &child, 8);
}

uint8_t* OwlBTree::internalKeyPtr(uint8_t* p, uint16_t idx, uint32_t klen) { return p + NODE_HEADER_SIZE + 8 + idx * (8 + klen); }

int OwlBTree::compareKeys(const void* a, const void* b) const
{
	if (hdr_.key_type == KeyType::NUM && hdr_.key_len == sizeof(long long))
	{
		long long va, vb;
		std::memcpy(&va, a, sizeof(long long));
		std::memcpy(&vb, b, sizeof(long long));
		if (va < vb) return -1;
		if (va > vb) return 1;
		return 0;
	}

	const char* sa = static_cast<const char*>(a);
	const char* sb = static_cast<const char*>(b);
	size_t la = ::strnlen(sa, hdr_.key_len);
	size_t lb = ::strnlen(sb, hdr_.key_len);
	size_t minLen = std::min(la, lb);

	int cmp = std::memcmp(sa, sb, minLen);
	if (cmp != 0)
	{
		return cmp;
	}
	if (la < lb) return -1;
	if (la > lb) return 1;
	return 0;
}

void OwlBTree::open(const std::string& filename, const std::string& mode, uint32_t key_off, uint32_t key_len, uint32_t rec_len,
	KeyType key_type)
{
	close();

	active_key_idx_ = -1;
	filename_ = filename;
	open_mode_ = mode;
	last_dir_ = 0;

	max_leaf_keys_ = static_cast<uint16_t>((PAGE_SIZE - NODE_HEADER_SIZE) / (key_len + rec_len));
	max_internal_keys_ = static_cast<uint16_t>((PAGE_SIZE - NODE_HEADER_SIZE - 8) / (key_len + 8));

	if (mode == "w")
	{
		fp_ = nullptr;
	} else if (mode == "r")
	{
		fp_ = openBinaryFile(filename.c_str(), "rb");
		if (!fp_)
		{
			setStatus("35");
			return;
		}
	} else
	{
		fp_ = openBinaryFile(filename.c_str(), "r+b");
	}

	if (!fp_)
	{
		fp_ = openBinaryFile(filename.c_str(), "w+b");
		if (!fp_)
		{
			setStatus(btIOError);
			return;
		}
		allocPage();
		uint64_t root_off = allocPage();
		hdr_.root_offset = root_off;
		hdr_.first_leaf_offset = root_off;
		hdr_.key_offset = key_off;
		hdr_.key_len = key_len;
		hdr_.rec_len = rec_len;
		hdr_.key_type = key_type;
		saveHeader();

		uint8_t root[PAGE_SIZE] = { 0 };
		nodeSetLeaf(root, true);
		writePage(root_off, root);
	} else
	{
		uint8_t buf[PAGE_SIZE];
		readPage(0, buf);
		std::memcpy(&hdr_, buf, sizeof(BTreeHeader));

		if (hdr_.key_len != key_len || hdr_.rec_len != rec_len || hdr_.key_offset != key_off)
		{
			std::cerr << "Fout: Bestand '" << filename << "' heeft een andere recordindeling.\n";
			std::fclose(fp_);
			fp_ = nullptr;
			setStatus(btFileOpenError);
			return;
		}
	}

	cur_leaf_offset_ = hdr_.first_leaf_offset;
	cur_key_index_ = 0;
	setStatus(btSuccess);
}

void OwlBTree::addAltKey(uint32_t key_off, uint32_t key_len, KeyType key_type, bool allow_duplicates)
{
	if (!fp_ || alt_keys_.size() >= MAX_ALT_KEYS) return;

	size_t idx = alt_keys_.size();
	AltKeyDef ak;
	ak.key_offset = key_off;
	ak.key_len = key_len;
	ak.key_type = key_type;
	ak.allow_duplicates = allow_duplicates;
	ak.idx_bt = std::make_unique<OwlBTree>();

	std::string idx_filename = filename_ + ".idx" + std::to_string(idx);

	uint32_t idx_klen = allow_duplicates ? (key_len + hdr_.key_len) : key_len;
	uint32_t idx_rlen = hdr_.key_len;

	ak.idx_bt->open(idx_filename, open_mode_, 0, idx_klen, idx_klen + idx_rlen, KeyType::STR);
	if (ak.idx_bt->getStatus() != btSuccess)
	{
		setStatus(ak.idx_bt->getStatus());
		return;
	}

	alt_keys_.push_back(std::move(ak));
}

void OwlBTree::buildAltEntry(const AltKeyDef& ak, const char* record, std::vector<char>& out_buf) const
{
	uint32_t klen = ak.key_len;
	uint32_t pklen = hdr_.key_len;
	out_buf.resize(ak.idx_bt->hdr_.rec_len + pklen, 0);

	std::memcpy(out_buf.data(), record + ak.key_offset, klen);
	if (ak.allow_duplicates)
	{
		std::memcpy(out_buf.data() + klen, record + hdr_.key_offset, pklen);
		std::memcpy(out_buf.data() + klen + pklen, record + hdr_.key_offset, pklen);
	} else
	{
		std::memcpy(out_buf.data() + klen, record + hdr_.key_offset, pklen);
	}
}

bool OwlBTree::stepForward(char* record)
{
	uint8_t page[PAGE_SIZE];
	while (cur_leaf_offset_ != 0)
	{
		readPage(cur_leaf_offset_, page);
		uint16_t n = nodeNumKeys(page);

		if (cur_key_index_ < n)
		{
			if (record)
			{
				uint8_t* entry = leafEntryPtr(page, cur_key_index_, hdr_.key_len, hdr_.rec_len);
				std::memcpy(record, entry + hdr_.key_len, hdr_.rec_len);
			}
			cur_key_index_++;
			return true;
		} else
		{
			cur_leaf_offset_ = nodeNextLeaf(page);
			cur_key_index_ = 0;
		}
	}
	return false;
}

bool OwlBTree::stepBackward(char* record)
{
	uint8_t page[PAGE_SIZE];
	while (cur_leaf_offset_ != 0)
	{
		readPage(cur_leaf_offset_, page);

		if (cur_key_index_ > 0)
		{
			cur_key_index_--;
			if (record)
			{
				uint8_t* entry = leafEntryPtr(page, cur_key_index_, hdr_.key_len, hdr_.rec_len);
				std::memcpy(record, entry + hdr_.key_len, hdr_.rec_len);
			}
			return true;
		} else
		{
			uint64_t prv = nodePrevLeaf(page);
			if (prv == 0)
			{
				cur_leaf_offset_ = 0;
				break;
			}
			cur_leaf_offset_ = prv;
			readPage(prv, page);
			cur_key_index_ = nodeNumKeys(page);
		}
	}
	return false;
}

bool OwlBTree::insertRecursive(uint64_t node_off, const char* key, const char* record, uint8_t* up_key, uint64_t& right_child,
	bool& duplicate)
{
	uint8_t page[PAGE_SIZE];
	readPage(node_off, page);
	uint16_t n = nodeNumKeys(page);
	uint32_t klen = hdr_.key_len;
	uint32_t rlen = hdr_.rec_len;

	if (nodeIsLeaf(page))
	{
		uint16_t pos = 0;
		while (pos < n)
		{
			uint8_t* entry = leafEntryPtr(page, pos, klen, rlen);
			int cmp = compareKeys(key, entry);
			if (cmp == 0)
			{
				duplicate = true;
				return false;
			}
			if (cmp < 0) break;
			pos++;
		}

		size_t entry_sz = klen + rlen;
		std::vector<uint8_t> temp((n + 1) * entry_sz);
		std::memcpy(temp.data(), page + NODE_HEADER_SIZE, pos * entry_sz);
		std::memcpy(temp.data() + pos * entry_sz, key, klen);
		std::memcpy(temp.data() + pos * entry_sz + klen, record, rlen);
		std::memcpy(temp.data() + (pos + 1) * entry_sz, page + NODE_HEADER_SIZE + pos * entry_sz, (n - pos) * entry_sz);
		n++;

		if (n <= max_leaf_keys_)
		{
			nodeSetNumKeys(page, n);
			std::memcpy(page + NODE_HEADER_SIZE, temp.data(), n * entry_sz);
			writePage(node_off, page);
			return false;
		}

		uint16_t split = n / 2;
		uint64_t new_leaf_off = allocPage();
		uint8_t new_page[PAGE_SIZE] = { 0 };
		nodeSetLeaf(new_page, true);

		nodeSetNumKeys(page, split);
		std::memcpy(page + NODE_HEADER_SIZE, temp.data(), split * entry_sz);

		nodeSetNumKeys(new_page, n - split);
		std::memcpy(new_page + NODE_HEADER_SIZE, temp.data() + split * entry_sz, (n - split) * entry_sz);

		uint64_t old_next = nodeNextLeaf(page);
		nodeSetNextLeaf(new_page, old_next);
		nodeSetPrevLeaf(new_page, node_off);
		nodeSetNextLeaf(page, new_leaf_off);

		writePage(node_off, page);
		writePage(new_leaf_off, new_page);

		if (old_next != 0)
		{
			uint8_t next_p[PAGE_SIZE];
			readPage(old_next, next_p);
			nodeSetPrevLeaf(next_p, new_leaf_off);
			writePage(old_next, next_p);
		}
		std::memcpy(up_key, temp.data() + split * entry_sz, klen);
		right_child = new_leaf_off;
		return true;
	} else
	{
		uint16_t pos = 0;
		while (pos < n && compareKeys(key, internalKeyPtr(page, pos, klen)) >= 0)
		{
			pos++;
		}
		uint64_t child_off = internalGetChild(page, pos, klen);
		std::vector<uint8_t> child_up_key(klen);
		uint64_t child_right = 0;
		if (!insertRecursive(child_off, key, record, child_up_key.data(), child_right, duplicate))
		{
			return false;
		}
		size_t pair_sz = klen + 8;
		std::vector<uint8_t> temp(8 + (n + 1) * pair_sz);
		std::memcpy(temp.data(), page + NODE_HEADER_SIZE, 8 + pos * pair_sz);
		std::memcpy(temp.data() + 8 + pos * pair_sz, child_up_key.data(), klen);
		std::memcpy(temp.data() + 8 + pos * pair_sz + klen, &child_right, 8);
		std::memcpy(temp.data() + 8 + (pos + 1) * pair_sz, page + NODE_HEADER_SIZE + 8 + pos * pair_sz, (n - pos) * pair_sz);
		n++;
		if (n <= max_internal_keys_)
		{
			nodeSetNumKeys(page, n);
			std::memcpy(page + NODE_HEADER_SIZE, temp.data(), 8 + n * pair_sz);
			writePage(node_off, page);
			return false;
		}
		uint16_t split = n / 2;
		uint64_t new_int_off = allocPage();
		uint8_t new_page[PAGE_SIZE] = { 0 };
		nodeSetLeaf(new_page, false);
		nodeSetNumKeys(page, split);
		std::memcpy(page + NODE_HEADER_SIZE, temp.data(), 8 + split * pair_sz);
		std::memcpy(up_key, temp.data() + 8 + split * pair_sz, klen);
		uint16_t right_keys = n - split - 1;
		nodeSetNumKeys(new_page, right_keys);
		std::memcpy(new_page + NODE_HEADER_SIZE, temp.data() + 8 + split * pair_sz + klen, 8 + right_keys * pair_sz);
		writePage(node_off, page);
		writePage(new_int_off, new_page);
		right_child = new_int_off;
		return true;
	}
}

void OwlBTree::writeSingleBt(const char* record)
{
	const char* key = record + hdr_.key_offset;
	std::vector<uint8_t> up_key(hdr_.key_len);
	uint64_t right_child = 0;
	bool duplicate = false;
	if (insertRecursive(hdr_.root_offset, key, record, up_key.data(), right_child, duplicate))
	{
		uint64_t new_root_off = allocPage();
		uint8_t new_root[PAGE_SIZE] = { 0 };
		nodeSetLeaf(new_root, false);
		nodeSetNumKeys(new_root, 1);
		internalSetChild(new_root, 0, hdr_.key_len, hdr_.root_offset);
		std::memcpy(internalKeyPtr(new_root, 0, hdr_.key_len), up_key.data(), hdr_.key_len);
		internalSetChild(new_root, 1, hdr_.key_len, right_child);
		writePage(new_root_off, new_root);
		hdr_.root_offset = new_root_off;
		saveHeader();
	}
	setStatus(duplicate ? btDuplicateKey : btSuccess);
}

void OwlBTree::deleteSingleBt(const char* record)
{
	const char* key = record + hdr_.key_offset;
	uint64_t curr = hdr_.root_offset;
	uint8_t page[PAGE_SIZE];
	uint32_t klen = hdr_.key_len;
	uint32_t rlen = hdr_.rec_len;
	size_t entry_sz = klen + rlen;
	while (curr != 0)
	{
		readPage(curr, page);
		uint16_t n = nodeNumKeys(page);
		if (nodeIsLeaf(page))
		{
			for (uint16_t i = 0; i < n; i++)
			{
				uint8_t* entry = leafEntryPtr(page, i, klen, rlen);
				int cmp = compareKeys(key, entry);
				if (cmp == 0)
				{
					if (i + 1 < n)
					{
						std::memmove(entry, leafEntryPtr(page, i + 1, klen, rlen), (n - i - 1) * entry_sz);
					}
					std::memset(leafEntryPtr(page, n - 1, klen, rlen), 0, entry_sz);
					nodeSetNumKeys(page, n - 1);
					writePage(curr, page);
					if (cur_leaf_offset_ == curr && cur_key_index_ > i) cur_key_index_--;
					setStatus(btSuccess);
					return;
				}
				if (cmp < 0) break;
			}
			setStatus(btRecordNotFound);
			return;
		} else
		{
			uint16_t pos = 0;
			while (pos < n && compareKeys(key, internalKeyPtr(page, pos, klen)) >= 0) pos++;
			curr = internalGetChild(page, pos, klen);
		}
	}
	setStatus(btRecordNotFound);
}

void OwlBTree::write(const char* record)
{
	for (auto& ak : alt_keys_)
	{
		if (!ak.allow_duplicates && ak.idx_bt)
		{
			std::vector<char> chk_buf(ak.idx_bt->hdr_.rec_len, 0);
			std::memcpy(chk_buf.data(), record + ak.key_offset, ak.key_len);
			ak.idx_bt->readRandom(chk_buf.data());
			if (ak.idx_bt->getStatus() == btSuccess)
			{
				setStatus(btDuplicateKey);
				return;
			}
		}
	}
	writeSingleBt(record);
	if (file_status_ != btSuccess) return;
	for (auto& ak : alt_keys_)
	{
		if (ak.idx_bt)
		{
			std::vector<char> idx_rec;
			buildAltEntry(ak, record, idx_rec);
			ak.idx_bt->writeSingleBt(idx_rec.data());
		}
	}
}

void OwlBTree::readRandom(char* record)
{
	active_key_idx_ = -1;
	const char* key = record + hdr_.key_offset;
	uint64_t curr = hdr_.root_offset;
	uint8_t page[PAGE_SIZE];
	uint32_t klen = hdr_.key_len;
	uint32_t rlen = hdr_.rec_len;
	while (curr != 0)
	{
		readPage(curr, page);
		uint16_t n = nodeNumKeys(page);
		if (nodeIsLeaf(page))
		{
			for (uint16_t i = 0; i < n; i++)
			{
				uint8_t* entry = leafEntryPtr(page, i, klen, rlen);
				int cmp = compareKeys(key, entry);
				if (cmp == 0)
				{
					std::memcpy(record, entry + klen, rlen);
					setStatus(btSuccess);
					return;
				}
				if (cmp < 0) break;
			}
			setStatus(btRecordNotFound);
			return;
		} else
		{
			uint16_t pos = 0;
			while (pos < n && compareKeys(key, internalKeyPtr(page, pos, klen)) >= 0) pos++;
			curr = internalGetChild(page, pos, klen);
		}
	}
	setStatus(btRecordNotFound);
}

void OwlBTree::readRandomAlt(char* record, int alt_idx)
{
	if (alt_idx < 0 || static_cast<size_t>(alt_idx) >= alt_keys_.size() || !alt_keys_[alt_idx].idx_bt)
	{
		setStatus(btRecordNotFound);
		return;
	}
	startAlt(record, StartOp::EQ, alt_idx);
	if (file_status_ == btSuccess)
	{
		readNext(record);
	}
}

void OwlBTree::readNext(char* record)
{
	if (active_key_idx_ >= 0 && static_cast<size_t>(active_key_idx_) < alt_keys_.size())
	{
		auto& ak = alt_keys_[active_key_idx_];
		std::vector<char> idx_buf(ak.idx_bt->hdr_.rec_len);
		ak.idx_bt->readNext(idx_buf.data());
		if (ak.idx_bt->getStatus() == btSuccess)
		{
			int saved_idx = active_key_idx_;
			std::memcpy(record + hdr_.key_offset, idx_buf.data() + ak.idx_bt->hdr_.key_len, hdr_.key_len);
			readRandom(record);
			active_key_idx_ = saved_idx;
		} else
		{
			setStatus(ak.idx_bt->getStatus());
		}
		return;
	}
	if (last_dir_ == -1) stepForward(nullptr);
	if (stepForward(record))
	{
		last_dir_ = 1;
		setStatus(btSuccess);
	} else
	{
		last_dir_ = 0;
		setStatus(btEOF);
	}
}

void OwlBTree::readPrevious(char* record)
{
	if (active_key_idx_ >= 0 && static_cast<size_t>(active_key_idx_) < alt_keys_.size())
	{
		auto& ak = alt_keys_[active_key_idx_];
		std::vector<char> idx_buf(ak.idx_bt->hdr_.rec_len);
		ak.idx_bt->readPrevious(idx_buf.data());
		if (ak.idx_bt->getStatus() == btSuccess)
		{
			int saved_idx = active_key_idx_;
			std::memcpy(record + hdr_.key_offset, idx_buf.data() + ak.idx_bt->hdr_.key_len, hdr_.key_len);
			readRandom(record);
			active_key_idx_ = saved_idx;
		} else
		{
			setStatus(ak.idx_bt->getStatus());
		}
		return;
	}
	if (last_dir_ == 1) stepBackward(nullptr);
	if (stepBackward(record))
	{
		last_dir_ = -1;
		setStatus(btSuccess);
	} else
	{
		last_dir_ = 0;
		setStatus(btEOF);
	}
}

void OwlBTree::start(const char* record, StartOp op)
{
	active_key_idx_ = -1;
	const char* key = record + hdr_.key_offset;
	uint64_t curr = hdr_.root_offset;
	uint8_t page[PAGE_SIZE];
	uint32_t klen = hdr_.key_len;
	uint32_t rlen = hdr_.rec_len;
	while (curr != 0)
	{
		readPage(curr, page);
		uint16_t n = nodeNumKeys(page);
		if (nodeIsLeaf(page))
		{
			if (op == StartOp::LT || op == StartOp::LE)
			{
				for (int i = static_cast<int>(n) - 1; i >= 0; i--)
				{
					uint8_t* entry = leafEntryPtr(page, static_cast<uint16_t>(i), klen, rlen);
					int cmp = compareKeys(entry, key);
					if ((op == StartOp::LT) ? (cmp < 0) : (cmp <= 0))
					{
						cur_leaf_offset_ = curr;
						cur_key_index_ = static_cast<uint16_t>(i + 1);
						setStatus(btSuccess);
						return;
					}
				}
				uint64_t prv = nodePrevLeaf(page);
				while (prv != 0)
				{
					uint8_t prev_p[PAGE_SIZE];
					readPage(prv, prev_p);
					uint16_t pn = nodeNumKeys(prev_p);
					if (pn > 0)
					{
						cur_leaf_offset_ = prv;
						cur_key_index_ = pn;
						setStatus(btSuccess);
						return;
					}
					prv = nodePrevLeaf(prev_p);
				}
				setStatus(btRecordNotFound);
				return;
			}
			for (uint16_t i = 0; i < n; i++)
			{
				uint8_t* entry = leafEntryPtr(page, i, klen, rlen);
				int cmp = compareKeys(entry, key);
				if ((op == StartOp::EQ && cmp == 0) || (op == StartOp::GT && cmp > 0) || (op == StartOp::GE && cmp >= 0))
				{
					cur_leaf_offset_ = curr;
					cur_key_index_ = i;
					setStatus(btSuccess);
					return;
				}
			}
			if (op == StartOp::GT || op == StartOp::GE)
			{
				uint64_t nxt = nodeNextLeaf(page);
				while (nxt != 0)
				{
					uint8_t next_p[PAGE_SIZE];
					readPage(nxt, next_p);
					if (nodeNumKeys(next_p) > 0)
					{
						cur_leaf_offset_ = nxt;
						cur_key_index_ = 0;
						setStatus(btSuccess);
						return;
					}
					nxt = nodeNextLeaf(next_p);
				}
			}
			setStatus(btRecordNotFound);
			return;
		} else
		{
			uint16_t pos = 0;
			if (op == StartOp::LT || op == StartOp::LE)
			{
				while (pos < n && compareKeys(key, internalKeyPtr(page, pos, klen)) > 0) pos++;
			} else
			{
				while (pos < n && compareKeys(key, internalKeyPtr(page, pos, klen)) >= 0) pos++;
			}
			curr = internalGetChild(page, pos, klen);
		}
	}
	setStatus(btRecordNotFound);
}

void OwlBTree::startAlt(const char* record, StartOp op, int alt_idx)
{
	if (alt_idx < 0 || static_cast<size_t>(alt_idx) >= alt_keys_.size() || !alt_keys_[alt_idx].idx_bt)
	{
		setStatus(btRecordNotFound);
		return;
	}
	auto& ak = alt_keys_[alt_idx];
	uint32_t klen = ak.key_len;
	uint32_t pklen = hdr_.key_len;
	std::vector<char> search_rec(ak.idx_bt->hdr_.rec_len + pklen, 0);
	std::memcpy(search_rec.data(), record + ak.key_offset, klen);
	StartOp effective_op = op;
	if (ak.allow_duplicates)
	{
		if (op == StartOp::EQ)
		{
			std::memset(search_rec.data() + klen, 0x00, pklen);
			effective_op = StartOp::GE;
		} else if (op == StartOp::GT || op == StartOp::LE)
		{
			std::memset(search_rec.data() + klen, 0xFF, pklen);
		} else
		{
			std::memset(search_rec.data() + klen, 0x00, pklen);
		}
	}
	ak.idx_bt->start(search_rec.data(), effective_op);
	if (ak.allow_duplicates && op == StartOp::EQ && ak.idx_bt->getStatus() == "00")
	{
		uint8_t page[PAGE_SIZE];
		ak.idx_bt->readPage(ak.idx_bt->cur_leaf_offset_, page);
		uint8_t* entry = leafEntryPtr(page, ak.idx_bt->cur_key_index_, ak.idx_bt->hdr_.key_len, ak.idx_bt->hdr_.rec_len);
		if (std::memcmp(entry, record + ak.key_offset, klen) != 0)
		{
			setStatus(btRecordNotFound);
			return;
		}
	}
	active_key_idx_ = alt_idx;
	setStatus(ak.idx_bt->getStatus());
}

void OwlBTree::rewrite(const char* record)
{
	std::vector<char> old_rec(hdr_.rec_len);
	std::memcpy(old_rec.data(), record, hdr_.rec_len);
	int saved_active = active_key_idx_;
	readRandom(old_rec.data());
	if (file_status_ != btSuccess)
	{
		active_key_idx_ = saved_active;
		return;
	}
	const char* key = record + hdr_.key_offset;
	uint64_t curr = hdr_.root_offset;
	uint8_t page[PAGE_SIZE];
	uint32_t klen = hdr_.key_len;
	uint32_t rlen = hdr_.rec_len;
	bool updated = false;
	while (curr != 0 && !updated)
	{
		readPage(curr, page);
		uint16_t n = nodeNumKeys(page);
		if (nodeIsLeaf(page))
		{
			for (uint16_t i = 0; i < n; i++)
			{
				uint8_t* entry = leafEntryPtr(page, i, klen, rlen);
				int cmp = compareKeys(key, entry);
				if (cmp == 0)
				{
					std::memcpy(entry + klen, record, rlen);
					writePage(curr, page);
					updated = true;
					break;
				}
				if (cmp < 0) break;
			}
			break;
		} else
		{
			uint16_t pos = 0;
			while (pos < n && compareKeys(key, internalKeyPtr(page, pos, klen)) >= 0) pos++;
			curr = internalGetChild(page, pos, klen);
		}
	}
	if (!updated)
	{
		active_key_idx_ = saved_active;
		setStatus(btRecordNotFound);
		return;
	}
	for (auto& ak : alt_keys_)
	{
		if (ak.idx_bt)
		{
			std::vector<char> old_entry;
			std::vector<char> new_entry;
			buildAltEntry(ak, old_rec.data(), old_entry);
			buildAltEntry(ak, record, new_entry);
			if (std::memcmp(old_entry.data(), new_entry.data(), ak.idx_bt->hdr_.key_len) != 0)
			{
				ak.idx_bt->deleteSingleBt(old_entry.data());
				ak.idx_bt->writeSingleBt(new_entry.data());
			}
		}
	}
	active_key_idx_ = saved_active;
	setStatus(btSuccess);
}

void OwlBTree::remove(const char* record)
{
	std::vector<char> old_rec(hdr_.rec_len);
	std::memcpy(old_rec.data(), record, hdr_.rec_len);
	int saved_active = active_key_idx_;
	readRandom(old_rec.data());
	if (file_status_ != btSuccess)
	{
		active_key_idx_ = saved_active;
		return;
	}
	for (auto& ak : alt_keys_)
	{
		if (ak.idx_bt)
		{
			std::vector<char> old_entry;
			buildAltEntry(ak, old_rec.data(), old_entry);
			ak.idx_bt->deleteSingleBt(old_entry.data());
		}
	}
	deleteSingleBt(old_rec.data());
	active_key_idx_ = saved_active;
}

void OwlBTree::close()
{
	alt_keys_.clear();  // Destructors van std::unique_ptr sluiten de index-bestanden automatisch
	if (fp_)
	{
		std::fclose(fp_);
		fp_ = nullptr;
	}
	setStatus(btSuccess);
}
