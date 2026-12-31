
#define Uses_OwlFrameWindow
#define Uses_OwlColorPalette
#define Uses_OwlMessageBox
#define Uses_OwlLine
#define Uses_OwlActionLabel
#define Uses_OwlDialog
#define Uses_OwlButton
#define Uses_OwlInputLine
#define Uses_OwlEvent
#define Uses_OwlDisplay

#include "ArticleView.h"
#include <cstdio>

ArticleView::ArticleView(int x, int y, int h, int w, std::string title)
	: OwlWindow(x, y, h, w, title)
{
	OwlColorPalette pal;
	pal.setWindowColors(cBlack); 
	pal.set(palActiveBorder, OwlDisplay::makeColor(cWhite, cBlack, aBold));
	this->setPalette(pal);

	this->insert(new OwlActionLabel(40, LINES - 6, "6) Add", this, &ArticleView::addArticle, kbF6));
	this->insert(new OwlActionLabel(40, LINES - 5, "7) Search", this, &ArticleView::searchArticle, kbF7));
	this->insert(new OwlActionLabel(40, LINES - 4, "8) Delete", this, &ArticleView::deleteArticle, kbF8));
	this->insert(new OwlActionLabel(40, LINES - 3, "9) Modify", this, &ArticleView::modifyArticle, kbF9));
	this->insert(new OwlLine(0, LINES - 7, COLS));

	this->insert(new OwlLabel(COLS - 9, LINES - 3, "12) Exit"));

	initialize();
}

ArticleView::~ArticleView()
{
	bt.close();
}

void ArticleView::initialize()
{
	uint32_t keyOff = static_cast<uint32_t>(offsetof(ArticleRecord, id));
	uint32_t keyLen = static_cast<uint32_t>(sizeof(ArticleRecord::id));
	uint32_t recLen = static_cast<uint32_t>(sizeof(ArticleRecord));

	bt.open("ARTICLE.DAT", "r+b", keyOff, keyLen, recLen, OwlBTree::KeyType::STR);

	if (!bt.isOpen() || bt.getStatus() != btSuccess)
	{
		// Maak bestand aan als het nog niet bestaat
		bt.open("ARTICLE.DAT", "w+b", keyOff, keyLen, recLen, OwlBTree::KeyType::STR);
	}

	if (!bt.isOpen() || bt.getStatus() != btSuccess)
	{
		messageBox("BTree fout", "Openen articles mislukt, status: " + bt.getStatus(), msgError);
		return;
	}

	// Laad direct alle bestaande artikelen in
	loadArticles();
}

// Nieuwe methode om de BTree van begin tot eind uit te lezen
void ArticleView::loadArticles()
{
	articles.clear();

	if (!bt.isOpen())
	{
		return;
	}

	// Positioneer de BTree op het allereerste record (>= lege sleutel)
	ArticleRecord startRec{};
	bt.start(reinterpret_cast<const char*>(&startRec), OwlBTree::StartOp::GE);

	// Als de boom niet leeg is, lees alle records één voor één uit tot EOF ("10")
	if (bt.getStatus() == btSuccess)
	{
		ArticleRecord rec{};
		while (true)
		{
			bt.readNext(reinterpret_cast<char*>(&rec));
			if (bt.getStatus() != btSuccess) // Stopt bij btEOF ("10")
			{
				break;
			}
			articles.push_back(rec);
		}
	}
	if (articles.empty())
	{
		selectedIndex = 0;
		topIndex = 0;
	} else if (selectedIndex >= static_cast<int>(articles.size()))
	{
		selectedIndex = static_cast<int>(articles.size()) - 1;
	}
}

int ArticleView::getVisibleRows() const
{
	OwlRect bounds = getClippedBounds();
	int rows = bounds.height - 9; // Ruimte boven je scheidingslijn
	return (rows > 0) ? rows : 0;
}

void ArticleView::paint()
{
	OwlWindow::paint();

	OwlRect bounds = getClippedBounds();
	if (bounds.isEmpty())
	{
		return;
	}

	OwlDisplay d;
	attr_t headerAttr = OwlDisplay::makeColor(cYellow, cBlack, aBold);
	attr_t normalAttr = OwlDisplay::makeColor(cWhite, cBlack, 0);
	attr_t selectedAttr = OwlDisplay::makeColor(cBlack, cWhite, aBold); // Selectiebalk

	// 1. Kolomkoppen
	char headerBuf[80];
	std::snprintf(headerBuf, sizeof(headerBuf), "%-10s %-22s %10s", "ID", "Description", "Price");
	d.moveChar(kbSpace, 0, bounds.width, headerAttr);
	d.moveStr(headerBuf, 2, headerAttr);
	d.writeLine(bounds.screenY + 1, bounds.screenX, bounds.width, 1);

	// 2. Zorg dat selectedIndex altijd binnen het zichtbare venster (topIndex) valt
	int maxRows = getVisibleRows();
	if (selectedIndex < topIndex)
	{
		topIndex = selectedIndex;
	} else if (selectedIndex >= topIndex + maxRows)
	{
		topIndex = selectedIndex - maxRows + 1;
	}

	// 3. Teken de zichtbare regels
	for (int i = 0; i < maxRows; ++i)
	{
		int artIdx = topIndex + i;
		if (artIdx >= static_cast<int>(articles.size()))
		{
			break;
		}

		const auto& art = articles[artIdx];
		char rowBuf[80];
		std::snprintf(rowBuf, sizeof(rowBuf), "%-10s %-22s %10.2f", art.id, art.description, art.prijs);

		// Kies de kleur op basis van of deze regel geselecteerd is
		attr_t currentAttr = (artIdx == selectedIndex) ? selectedAttr : normalAttr;

		d.moveChar(kbSpace, 0, bounds.width, currentAttr);
		d.moveStr(rowBuf, 2, currentAttr);
		d.writeLine(bounds.screenY + 3 + i, bounds.screenX, bounds.width, 1);
	}
}

void ArticleView::addArticle()
{
	OwlDialog* dlg = new OwlDialog(10, 54, "Add Article");
	dlg->insert(new OwlLabel(2, 2, "Article ID"));
	OwlInputLine* articleFld = new OwlInputLine(15, 2, 8, 8);
	dlg->insert(articleFld);
	dlg->insert(new OwlLabel(2, 4, "Description"));
	OwlInputLine* descFld = new OwlInputLine(15, 4, 20, 20);
	dlg->insert(descFld);
	dlg->insert(new OwlLabel(2, 6, "Price"));
	OwlInputLine* priceFld = new OwlInputLine(15, 6, 8, 8, InputMode::Decimal);
	dlg->insert(priceFld);
	dlg->insert(new OwlButton(10, 8, 11, "~O~K", cmOK, true));
	dlg->insert(new OwlButton(25, 8, 12, "~C~ancel", cmCancel));
	// Geef nullptr en false mee zodat execDialog dlg nog niet verwijdert
	int result = execDialog(dlg, nullptr, false);

	if (result == cmOK)
	{
		ArticleRecord record{};
		strncpy_s(record.id, articleFld->getData().c_str(), _TRUNCATE);
		strncpy_s(record.description, descFld->getData().c_str(), _TRUNCATE);
		record.prijs = priceFld->getDouble();

		bt.write(reinterpret_cast<const char*>(&record));
		if (bt.getStatus() == btSuccess)
		{
			loadArticles();
			paint();
		} else if (bt.getStatus() == btDuplicateKey)
		{
			messageBox("Fout", "Dit Article ID bestaat al!", msgError);
		}
	}

	// Ruim het dialoogvenster (en alle child-controls) nu pas netjes op
	delete dlg;
}

void ArticleView::modifyArticle()
{
	// 1. Controleer of er een artikel geselecteerd is
	if (articles.empty() || selectedIndex < 0 || selectedIndex >= static_cast<int>(articles.size()))
	{
		return;
	}

	// 2. Haal het exacte record op uit de BTree via de sleutel (id)
	ArticleRecord record{};
	strncpy_s(record.id, articles[selectedIndex].id, _TRUNCATE);

	bt.readRandom(reinterpret_cast<char*>(&record));
	if (bt.getStatus() != btSuccess)
	{
		messageBox("Fout", "Artikel niet gevonden in bestand, status: " + bt.getStatus(), msgError);
		return;
	}

	// 3. Bouw het dialoogvenster en vul de huidige waarden alvast in
	OwlDialog* dlg = new OwlDialog(10, 54, "Modify Article");

	dlg->insert(new OwlLabel(2, 2, "Article ID"));
	// Toon het ID als niet-bewerkbaar label zodat de primaire sleutel niet wijzigt
	dlg->insert(new OwlLabel(15, 2, record.id));

	dlg->insert(new OwlLabel(2, 4, "Description"));
	OwlInputLine* descFld = new OwlInputLine(15, 4, 20, 20);
	descFld->setData(record.description);
	dlg->insert(descFld);

	dlg->insert(new OwlLabel(2, 6, "Price"));
	OwlInputLine* priceFld = new OwlInputLine(15, 6, 8, 8, InputMode::Decimal);
	char priceBuf[16];
	std::snprintf(priceBuf, sizeof(priceBuf), "%.2f", record.prijs);
	priceFld->setData(priceBuf);
	dlg->insert(priceFld);

	dlg->insert(new OwlButton(10, 8, 11, "~O~K", cmOK, true));
	dlg->insert(new OwlButton(25, 8, 12, "~C~ancel", cmCancel));

	// 4. Voer het dialoogvenster uit met autoDelete = false
	int result = execDialog(dlg, nullptr, false);

	if (result == cmOK)
	{
		// Overschrijf description en prijs (record.id blijft ongewijzigd!)
		std::memset(record.description, 0, sizeof(record.description));
		strncpy_s(record.description, descFld->getData().c_str(), _TRUNCATE);
		record.prijs = priceFld->getDouble();

		// 5. Schrijf de wijziging terug naar de BTree
		bt.rewrite(reinterpret_cast<const char*>(&record));
		if (bt.getStatus() == btSuccess)
		{
			loadArticles();
			paint();
		} else
		{
			messageBox("Fout", "Wijzigen mislukt, status: " + bt.getStatus(), msgError);
		}
	}

	delete dlg;
}

void ArticleView::deleteArticle()
{
	// 1. Controleer of er een artikel geselecteerd is
	if (articles.empty() || selectedIndex < 0 || selectedIndex >= static_cast<int>(articles.size()))
	{
		return;
	}

	const ArticleRecord& selected = articles[selectedIndex];

	// 2. Vraag bevestiging aan de gebruiker
	std::string msg = "Weet je zeker dat je artikel '" + std::string(selected.id) +
		" - " + std::string(selected.description) + "' wilt verwijderen?";
	int answer = messageBox("Delete Article", "Artikel '" + std::string(selected.id) + "' verwijderen?", msgConfirm);

	if (answer == cmOK)
	{
		// 3. Verwijder het record uit de BTree op basis van de sleutel (id)
		ArticleRecord record{};
		strncpy_s(record.id, selected.id, _TRUNCATE);

		bt.remove(reinterpret_cast<const char*>(&record));

		if (bt.getStatus() == btSuccess)
		{
			// 4. Herlaad de lijst en herteken (loadArticles zorgt dat selectedIndex geldig blijft)
			loadArticles();
			paint();
		} else
		{
			messageBox("Fout", "Verwijderen mislukt, status: " + bt.getStatus(), msgError);
		}
	}
}

void ArticleView::searchArticle()
{
	if (articles.empty())
	{
		messageBox("Search", "Er zijn geen artikelen om in te zoeken.", msgInfo);
		return;
	}

	// 1. Vraag het gezochte Article ID via een dialoogvenster
	OwlDialog* dlg = new OwlDialog(8, 44, "Search Article");
	dlg->insert(new OwlLabel(2, 2, "Article ID"));
	OwlInputLine* searchFld = new OwlInputLine(15, 2, 10, 8);
	dlg->insert(searchFld);
	dlg->insert(new OwlButton(8, 5, 11, "~O~K", cmOK, true));
	dlg->insert(new OwlButton(23, 5, 12, "~C~ancel", cmCancel));

	int result = execDialog(dlg, nullptr, false);
	if (result == cmOK)
	{
		std::string query = searchFld->getData();
		if (!query.empty())
		{
			// 2. Zoek in de BTree naar het eerste record >= ingevoerde ID
			ArticleRecord searchRec{};
			strncpy_s(searchRec.id, query.c_str(), _TRUNCATE);

			bt.start(reinterpret_cast<const char*>(&searchRec), OwlBTree::StartOp::GE);

			if (bt.getStatus() == btSuccess)
			{
				ArticleRecord foundRec{};
				bt.readNext(reinterpret_cast<char*>(&foundRec));

				if (bt.getStatus() == btSuccess)
				{
					// 3. Zoek de index van dit ID in de ingeladen lijst en verplaats de selectiebalk
					for (int i = 0; i < static_cast<int>(articles.size()); ++i)
					{
						if (std::strcmp(articles[i].id, foundRec.id) == 0)
						{
							selectedIndex = i;
							paint(); // Zorgt ook automatisch dat topIndex mee-scrollt
							break;
						}
					}
				} else
				{
					messageBox("Search", "Geen artikel gevonden vanaf ID: " + query, msgWarning);
				}
			} else
			{
				messageBox("Search", "Geen artikel gevonden vanaf ID: " + query, msgWarning);
			}
		}
	}

	delete dlg;
}

void ArticleView::handleEvent(OwlEvent* event)
{
	OwlWindow::handleEvent(event);

	if (event->eventType == keyEvent)
	{
		if (event->key == kbF12)
		{
			event->clear();
			close();
			return;
		}

		if (!articles.empty())
		{
			int maxIdx = static_cast<int>(articles.size()) - 1;
			bool moved = false;

			switch (event->key)
			{
			case kbUp:
				if (selectedIndex > 0)
				{
					selectedIndex--;
					moved = true;
				}
				event->clear();
				break;

			case kbDown:
				if (selectedIndex < maxIdx)
				{
					selectedIndex++;
					moved = true;
				}
				event->clear();
				break;

			case kbHome:
				if (selectedIndex != 0)
				{
					selectedIndex = 0;
					moved = true;
				}
				event->clear();
				break;

			case kbEnd:
				if (selectedIndex != maxIdx)
				{
					selectedIndex = maxIdx;
					moved = true;
				}
				event->clear();
				break;
			}

			if (moved)
			{
				paint();
			}
		}
	}
}
