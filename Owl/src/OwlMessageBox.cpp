//-----------------------------------------------------------------------------------
// Program    : OwlMessageBox.cpp
//
// Doel       : Implementation for OwlMessageBox class
//
// Author     : Johan den Boer
//-----------------------------------------------------------------------------------

#define Uses_OwlMessageBox
#define Uses_OwlFrameWindow
#define Uses_OwlDesktop
#define Uses_OwlApplication
#define Uses_OwlDisplay
#define Uses_OwlEvent
#define Uses_OwlKey
#define Uses_OwlColorPalette

#include <Owl.h>

using namespace owl;

//--------------------------------------------------------------------
static OwlColorPalette paletteForMessageMode(OwlMessageMode mode)
{
    switch (mode)
    {
    case msgError:
        return OwlColorPalette{
            COLOR_PAIR(23),              // palBackground: rood
            COLOR_PAIR(24) | A_BOLD,     // palBorder: wit op rood
            COLOR_PAIR(24) | A_BOLD,     // palText: wit op rood
            COLOR_PAIR(24) | A_BOLD,     // palTitle: wit op rood
            COLOR_PAIR(24) | A_BOLD      // palHotText
        };

    case msgWarning:
    case msgConfirm:                     // Gebruikt dezelfde opvallende gele kleurstelling als Warning
        return OwlColorPalette{
            COLOR_PAIR(25),              // palBackground: geel
            COLOR_PAIR(26),              // palBorder: zwart op geel
            COLOR_PAIR(26),              // palText: zwart op geel
            COLOR_PAIR(26) | A_BOLD,     // palTitle
            COLOR_PAIR(26) | A_BOLD      // palHotText
        };

    case msgInfo:
    default:
        return OwlColorPalette{
            COLOR_PAIR(20),              // palBackground: cyaan
            COLOR_PAIR(21) | A_BOLD,     // palBorder: geel op cyaan
            COLOR_PAIR(22) | A_BOLD,     // palText: wit op cyaan
            COLOR_PAIR(21) | A_BOLD,     // palTitle: geel op cyaan
            COLOR_PAIR(21) | A_BOLD      // palHotText
        };
    }
}

//--------------------------------------------------------------------
OwlMessageBox::OwlMessageBox(const std::string& title, const std::string& message, OwlMessageMode mode)
    : OwlFrameWindow(0, 0, 7, 40, title), message(message), mode(mode)
{
    OwlColorPalette palette = paletteForMessageMode(mode);
    setPalette(paletteForMessageMode(mode));
    setColor(palette.map(palBorder, cMessageBox));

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
    OwlFrameWindow::paint();

    OwlDisplay b;
    OwlDimension dim = getDimensions();
    int x = dim.getX();
    int y = dim.getY();
    int w = dim.getWidth();
    int h = dim.getHeight();

    attr_t textAttr = mapColor(palText, getColor());

    // 1. Bericht op regel 2
    std::string displayMsg = message;
    if (static_cast<int>(displayMsg.length()) > w - 4)
    {
        displayMsg = displayMsg.substr(0, static_cast<size_t>(w - 4));
    }
    int msgX = x + (w - static_cast<int>(displayMsg.length())) / 2;
    b.moveStr(displayMsg, 0, textAttr);
    b.writeLine(y + 2, msgX, static_cast<int>(displayMsg.length()), 1);

    // 2. Knoppen onderin
    if (mode == msgConfirm)
    {
        std::string okBtn = "[  OK  ]"; // 8 tekens
        std::string cancelBtn = "[Cancel]"; // 8 tekens
        int gap = 4;
        int totalBtnW = 8 + gap + 8; // 20 tekens breed
        int startX = x + (w - totalBtnW) / 2;

        // Geselecteerde knop krijgt cItemsel, niet-geselecteerde krijgt normale tekstkleur
        attr_t okAttr = (selectedBtn == 0) ? cItemsel : textAttr;
        attr_t cancelAttr = (selectedBtn == 1) ? cItemsel : textAttr;

        b.moveStr(okBtn, 0, okAttr);
        b.writeLine(y + h - 3, startX, 8, 1);

        b.moveStr(cancelBtn, 0, cancelAttr);
        b.writeLine(y + h - 3, startX + 8 + gap, 8, 1);
    } else
    {
        std::string okBtn = "[  OK  ]";
        int btnX = x + (w - static_cast<int>(okBtn.length())) / 2;
        b.moveStr(okBtn, 0, cItemsel);
        b.writeLine(y + h - 3, btnX, static_cast<int>(okBtn.length()), 1);
    }
}

//--------------------------------------------------------------------
void OwlMessageBox::handleEvent(OwlEvent* event)
{
    if (event->eventType == mouseEvent)
    {
        OwlDimension dim = getDimensions();
        int btnY = dim.getY() + dim.getHeight() - 3;

        if (mode == msgConfirm)
        {
            int gap = 4;
            int totalBtnW = 20;
            int startX = dim.getX() + (dim.getWidth() - totalBtnW) / 2;

            if (event->mouseY == btnY)
            {
                if (event->mouseX >= startX && event->mouseX < startX + 8)
                {
                    endModal(cmOK);
                    event->clear();
                } else if (event->mouseX >= startX + 8 + gap && event->mouseX < startX + 20)
                {
                    endModal(cmCancel);
                    event->clear();
                }
            }
        } else
        {
            int btnWidth = 8;
            int btnX = dim.getX() + (dim.getWidth() - btnWidth) / 2;

            if (event->mouseY == btnY &&
                event->mouseX >= btnX &&
                event->mouseX < btnX + btnWidth)
            {
                endModal(cmOK);
                event->clear();
            }
        }
        return;
    }

    if (event->eventType == keyEvent)
    {
        // Wissel tussen OK en Cancel met Tab of Pijltjestoetsen in msgConfirm-modus
        if (mode == msgConfirm &&
            (event->key == kbTab || event->key == kbLeft || event->key == kbRight))
        {
            selectedBtn = (selectedBtn == 0) ? 1 : 0;
            paint();
            event->clear();
            return;
        }

        if (event->key == kbEnter || event->key == kbReturn || event->key == KEY_ENTER || event->key == kbSpace)
        {
            if (mode == msgConfirm && selectedBtn == 1)
            {
                endModal(cmCancel);
            } else
            {
                endModal(cmOK);
            }
            event->clear();
        } else if (event->key == kbEsc)
        {
            endModal(cmCancel);
            event->clear();
        }
    }
}

//--------------------------------------------------------------------
int owl::messageBox(const std::string& title, const std::string& message, OwlMessageMode mode)
{
    OwlDesktop* desk = OwlApplication::getInstance()->getDesktop();
    OwlMessageBox* box = new OwlMessageBox(title, message, mode);
    return desk->execView(box);
}
