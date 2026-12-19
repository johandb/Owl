//-----------------------------------------------------------------------------------
// Program    : OwlFrameWindow.cpp
//
// Doel       : Implementation for OwlFrameWindow class
//
// Author     : Johan den Boer
//
// Created on : 20 mei 2009, 20:27
//-----------------------------------------------------------------------------------

//-----------------------------------------------------------------------------------
#define Uses_OwlFrameWindow
#define Uses_OwlWindow
#define Uses_OwlColorPalette

#include <Owl.h>

using namespace owl;

//-----------------------------------------------------------------------------------
OwlFrameWindow::OwlFrameWindow(int x, int y, int h, int w, std::string title)
    : OwlWindow(x, y, h, w, title)
{
    setColor(cWindow);
    setState(sfTopLevel, true);
}

//-----------------------------------------------------------------------------------
void OwlFrameWindow::paint()
{
    OwlDisplay b;
    OwlDimension dimension = getDimensions();

    bool isActive = getState(sfSelected) || getState(sfFocused);

    attr_t bgAttr = mapColor(palBackground, getColor());
    attr_t frameAttr = mapColor(palBorder, COLOR_PAIR(4));
    if (isActive)
    {
        frameAttr = mapColor(palActiveBorder, frameAttr);
    }
    attr_t titleAttr = isActive ? frameAttr : mapColor(palTitle, frameAttr);

    attr_t ul = isActive ? owlDoubleUL : owlSingleUL;
    attr_t ur = isActive ? owlDoubleUR : owlSingleUR;
    attr_t ll = isActive ? owlDoubleLL : owlSingleLL;
    attr_t lr = isActive ? owlDoubleLR : owlSingleLR;
    attr_t hl = isActive ? owlDoubleHL : owlSingleHL;
    attr_t vl = isActive ? owlDoubleVL : owlSingleVL;

    int x = dimension.getX();
    int y = dimension.getY();
    int w = dimension.getWidth();
    int h = dimension.getHeight();

    // 1. Bovenrand
    b.moveChar(ul, 0, 1, frameAttr);
    b.moveChar(hl, 1, w - 2, frameAttr);
    b.moveChar(ur, w - 1, 1, frameAttr);

    // Titel gecentreerd in de bovenrand
    std::string title = getTitle();
    if (!title.empty() && w > 4)
    {
        std::string displayTitle = " " + title + " ";
        if (static_cast<int>(displayTitle.length()) > w - 2)
        {
            displayTitle = displayTitle.substr(0, w - 2);
        }
        int titleX = (w - static_cast<int>(displayTitle.length())) / 2;
        b.moveStr(displayTitle, titleX, titleAttr);
    }
    b.writeLine(y, x, w, 1);

    // 2. Zijkanten & binnenkant
    b.moveChar(vl, 0, 1, frameAttr);
    b.moveChar(kbSpace, 1, w - 2, bgAttr);
    b.moveChar(vl, w - 1, 1, frameAttr);
    b.writeLine(y + 1, x, w, h - 2);

    // 3. Onderrand
    b.moveChar(ll, 0, 1, frameAttr);
    b.moveChar(hl, 1, w - 2, frameAttr);
    b.moveChar(lr, w - 1, 1, frameAttr);
    b.writeLine(y + h - 1, x, w, 1);

    // 4. Subviews tekenen
    for (WL it = childList.begin(); it != childList.end(); ++it)
    {
        (*it)->paint();
    }
}
