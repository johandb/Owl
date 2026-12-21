#ifndef OWL_BTREE_H
#define OWL_BTREE_H

#include <cstdio>
#include <cstdint>
#include <cstring>
#include <string>
#include <vector>
#include <memory>

const std::string btSuccess         = "00";
const std::string btEOF             = "10";
const std::string btSequenceError   = "21";
const std::string btDuplicateKey    = "22";
const std::string btRecordNotFound  = "23";
const std::string btIOError         = "30";
const std::string btFileOpenError   = "39";

class OwlBTree {
public:
    static constexpr size_t PAGE_SIZE = 4096;
    static constexpr size_t NODE_HEADER_SIZE = 24;
    static constexpr size_t MAX_ALT_KEYS = 8;

    enum class StartOp : int {
        EQ = 1,
        GT = 2,
        GE = 3,
        LT = 4,
        LE = 5
    };

    enum class KeyType : uint32_t {
        STR = 0,
        NUM = 1
    };

    OwlBTree();
    ~OwlBTree();

    // Voorkom kopiëren (vanwege bestands-pointers), verplaatsen (move) is wel toegestaan
    OwlBTree(const OwlBTree&) = delete;
    OwlBTree& operator=(const OwlBTree&) = delete;
    OwlBTree(OwlBTree&&) noexcept = default;
    OwlBTree& operator=(OwlBTree&&) noexcept = default;

    void open(const std::string& filename, const std::string& mode,
              uint32_t key_off, uint32_t key_len, uint32_t rec_len,
              KeyType key_type = KeyType::STR);

    void addAltKey(uint32_t key_off, uint32_t key_len,
                   KeyType key_type, bool allow_duplicates);

    void write(const char* record);
    void rewrite(const char* record);
    void remove(const char* record); // 'delete' is een gereserveerd keyword in C++

    void readRandom(char* record);
    void readRandomAlt(char* record, int alt_idx);
    void readNext(char* record);
    void readPrevious(char* record);

    void start(const char* record, StartOp op);
    void startAlt(const char* record, StartOp op, int alt_idx);

    void close();

    // Haal de 2-karakter file status op ("00", "10", "22", "23", etc.)
    std::string getStatus() const { return file_status_; }
    bool isOpen() const { return fp_ != nullptr; }

private:
    struct BTreeHeader {
        uint64_t root_offset = 0;
        uint64_t first_leaf_offset = 0;
        uint32_t key_offset = 0;
        uint32_t key_len = 0;
        uint32_t rec_len = 0;
        KeyType key_type = KeyType::STR;
    };

    struct AltKeyDef {
        std::unique_ptr<OwlBTree> idx_bt;
        uint32_t key_offset = 0;
        uint32_t key_len = 0;
        KeyType key_type = KeyType::STR;
        bool allow_duplicates = false;
    };

    std::FILE* fp_ = nullptr;
    std::string filename_;
    std::string open_mode_;
    BTreeHeader hdr_;

    uint16_t max_leaf_keys_ = 0;
    uint16_t max_internal_keys_ = 0;
    std::string file_status_ = "00";

    uint64_t cur_leaf_offset_ = 0;
    uint16_t cur_key_index_ = 0;
    int last_dir_ = 0;

    int active_key_idx_ = -1;
    std::vector<AltKeyDef> alt_keys_;

    // Hulpmethoden voor pagina- en nodebeheer
    void setStatus(const std::string& s);
    void readPage(uint64_t offset, uint8_t* buf) const;
    void writePage(uint64_t offset, const uint8_t* buf);
    uint64_t allocPage();
    void saveHeader();

    static bool nodeIsLeaf(const uint8_t* p);
    static void nodeSetLeaf(uint8_t* p, bool leaf);
    static uint16_t nodeNumKeys(const uint8_t* p);
    static void nodeSetNumKeys(uint8_t* p, uint16_t n);
    static uint64_t nodeNextLeaf(const uint8_t* p);
    static void nodeSetNextLeaf(uint8_t* p, uint64_t nxt);
    static uint64_t nodePrevLeaf(const uint8_t* p);
    static void nodeSetPrevLeaf(uint8_t* p, uint64_t prv);

    static uint8_t* leafEntryPtr(uint8_t* p, uint16_t idx, uint32_t klen, uint32_t rlen);
    static uint64_t internalGetChild(const uint8_t* p, uint16_t idx, uint32_t klen);
    static void internalSetChild(uint8_t* p, uint16_t idx, uint32_t klen, uint64_t child);
    static uint8_t* internalKeyPtr(uint8_t* p, uint16_t idx, uint32_t klen);

    int compareKeys(const void* a, const void* b) const;
    void buildAltEntry(const AltKeyDef& ak, const char* record, std::vector<char>& out_buf) const;

    bool stepForward(char* record);
    bool stepBackward(char* record);

    bool insertRecursive(uint64_t node_off, const char* key, const char* record,
                         uint8_t* up_key, uint64_t& right_child, bool& duplicate);
    void writeSingleBt(const char* record);
    void deleteSingleBt(const char* record);
};

#endif // OWL_BTREE_H
