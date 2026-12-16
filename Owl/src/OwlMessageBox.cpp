#define Uses_OwlMessageBox
#define Uses_OwlFrameWindow
#define Uses_OwlDesktop
#define Uses_OwlApplication
#define Uses_OwlDisplay
#define Uses_OwlEvent
#define Uses_OwlKey

#include <Owl.h>

using namespace owl;

//--------------------------------------------------------------------
OwlMessageBox::OwlMessageBox(const std::string& title, const std::string& message)
    : OwlFrameWindow(0, 0, 7, 40, title), message(message)
{
    setColor(cMessageBox); // Gebruikt jouw COLOR_PAIR(2) | aBold uit OwlDisplay.h!

    // Bereken breedte op basis van tekstlengte (minimaal 30, maximaal schermbreedte - 4)
    OwlDesktop* desk = OwlApplication::getInstance()->getDesktop();
    int maxW = desk->desktopWidth() - 4;
    int width = static_cast<int>(message.length()) + 6;
    if (width < 30) width = 30;
    if (width > maxW) width = maxW;
    int height = 7;

    // Centreer op het scherm
    int x = (desk->desktopWidth() - width) / 2;
    int y = (desk->desktopHeight() - height) / 2;

    // Pas dimensies aan (via winattr of setter)
    OwlDimension dim;
    dim.setX(x);
    dim.setY(y);
    dim.setWidth(width);
    dim.setHeigth(height);
    setDimensions(dim);
}

//--------------------------------------------------------------------
OwlMessageBox::~OwlMessageBox()
{
}

//--------------------------------------------------------------------
void OwlMessageBox::paint()
{
    // Teken eerst het kader en de titel via OwlFrameWindow
    OwlFrameWindow::paint();

    OwlDisplay b;
    OwlDimension dim = getDimensions();
    int x = dim.getX();
    int y = dim.getY();
    int w = dim.getWidth();
    int h = dim.getHeight();

    // 1. Teken het bericht op regel 2 binnen het venster
    std::string displayMsg = message;
    if (static_cast<int>(displayMsg.length()) > w - 4)
    {
        displayMsg = displayMsg.substr(0, w - 4);
    }
    int msgX = x + (w - static_cast<int>(displayMsg.length())) / 2;
    b.moveStr(displayMsg, 0, cMessageBox);
    b.writeLine(y + 2, msgX, static_cast<int>(displayMsg.length()), 1);

    // 2. Teken de [ OK ] knop onderin (gecentreerd)
    std::string okBtn = "[  OK  ]";
    int btnX = x + (w - static_cast<int>(okBtn.length())) / 2;
    b.moveStr(okBtn, 0, cItemsel); // Groene knop-highlight uit OwlDisplay.h
    b.writeLine(y + h - 3, btnX, static_cast<int>(okBtn.length()), 1);
}

//--------------------------------------------------------------------
void OwlMessageBox::handleEvent(OwlEvent* event)
{
    if (event->eventType == keyEvent)
    {
        if (event->key == kbEnter || event->key == kbReturn || event->key == KEY_ENTER || event->key == kbSpace)
        {
            endModal(cmOK);
            event->clear();
        }
        else if (event->key == kbEsc)
        {
            endModal(cmCancel);
            event->clear();
        }
    }
}

//--------------------------------------------------------------------
int owl::messageBox(const std::string& title, const std::string& message)
{
    OwlDesktop* desk = OwlApplication::getInstance()->getDesktop();
    OwlMessageBox* box = new OwlMessageBox(title, message);
    return desk->execView(box);
}
