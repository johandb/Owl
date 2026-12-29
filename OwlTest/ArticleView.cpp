
#define Uses_OwlFrameWindow
#define Uses_OwlColorPalette
#define Uses_OwlMessageBox
#define Uses_OwlLine
#define Uses_OwlActionLabel

#include "ArticleView.h"

ArticleView::ArticleView(int x, int y, int h, int w, std::string title)
	: OwlWindow(x, y, h, w, title)
{
	OwlColorPalette pal;
	pal.setWindowColors(cBlack); 
	pal.set(palActiveBorder, OwlDisplay::makeColor(cWhite, cBlack, aBold));
	this->setPalette(pal);

	this->insert(new OwlLine(0, LINES - 7, COLS));
	this->insert(new OwlActionLabel(40, LINES - 6, "6) Add", this, &ArticleView::addArticle, kbF6));
	this->insert(new OwlActionLabel(40, LINES - 5, "8) Delete", this, &ArticleView::addArticle, kbF8));
	this->insert(new OwlActionLabel(40, LINES - 4, "9) Modify", this, &ArticleView::addArticle, kbF9));

	this->insert(new OwlLabel(COLS - 9, LINES - 3, "12) Exit"));

	initialize();
}

ArticleView::~ArticleView()
{
	bt.close();
}

void ArticleView::initialize()
{
	bt.open("ARTICLE.DAT", "r+",
		static_cast<uint32_t>(offsetof(ArticleRecord, id)),
		static_cast<uint32_t>(sizeof(ArticleRecord::id)),
		static_cast<uint32_t>(sizeof(ArticleRecord)),
		OwlBTree::KeyType::STR
	);

	if (!bt.isOpen() || bt.getStatus() != btSuccess)
	{
		messageBox("BTree fout", "Openen articles mislukt, status: " + bt.getStatus(), msgError);
		return;
	}
}

void ArticleView::addArticle()
{
	messageBox("Article", "Add a new Article", msgInfo);
}

void ArticleView::handleEvent(OwlEvent* event)
{
	// Laat eerst child-controls (zoals OwlActionLabel) het event afhandelen
	OwlWindow::handleEvent(event);

	if (event->eventType == keyEvent && event->key == kbF12)
	{
		event->clear();
		close(); // Roept automatisch endModal(cmClose) aan als modalRunning == true
	}
}
