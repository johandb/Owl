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
#define Uses_OwlEvent
#define Uses_OwlKey

#include <Owl.h>
#include <algorithm>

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
    attr_t frameAttr = mapColor(palBorder, COLOR_PAIR(3));
    if (isActive)
    {
        frameAttr = mapColor(palActiveBorder, frameAttr);
    }
    if (getState(sfDragging) || getState(sfResizing))
    {
        frameAttr = COLOR_PAIR(4) | A_BOLD; // Groene rand tijdens slepen of resizen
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

    // Sluitknop linksboven op positie 2..4: [■]
    if (w >= 8)
    {
        attr_t closeAttr = COLOR_PAIR(3) | A_BOLD;
        b.moveStr("[", 2, frameAttr);
        b.moveChar(owlCloseBox, 3, 1, closeAttr);
        b.moveStr("]", 4, frameAttr);
    }

    // Titel gecentreerd in de bovenrand
    std::string title = getTitle();
    if (!title.empty() && w > 10)
    {
        std::string displayTitle = " " + title + " ";
        int maxTitleWidth = w - 8;
        if (static_cast<int>(displayTitle.length()) > maxTitleWidth)
        {
            displayTitle = displayTitle.substr(0, maxTitleWidth);
        }
        int titleX = (w - static_cast<int>(displayTitle.length())) / 2;
        if (titleX < 6)
        {
            titleX = 6;
        }
        b.moveStr(displayTitle, titleX, titleAttr);
    }
    b.writeLine(y, x, w, 1);

    // 2. Zijkanten & binnenkant
    b.moveChar(vl, 0, 1, frameAttr);
    b.moveChar(kbSpace, 1, w - 2, bgAttr);
    b.moveChar(vl, w - 1, 1, frameAttr);
    b.writeLine(y + 1, x, w, h - 2);

    // 3. Onderrand met resize-greep rechtsonder
    b.moveChar(ll, 0, 1, frameAttr);
    b.moveChar(hl, 1, w - 2, frameAttr);
    if (isActive)
    {
        attr_t resizeAttr = COLOR_PAIR(3) | A_BOLD;
        b.moveChar(lr, w - 1, 1, resizeAttr);
    } else
    {
        b.moveChar(lr, w - 1, 1, frameAttr);
    }
    b.writeLine(y + h - 1, x, w, 1);

    // 4. Subviews tekenen
    for (WL it = childList.begin(); it != childList.end(); ++it)
    {
        (*it)->paint();
    }
}

//-----------------------------------------------------------------------------------
void OwlFrameWindow::handleEvent(OwlEvent* event)
{
    // 0a. Actieve toetsenbord-verplaats-modus (Alt+M)
    if (keyboardMoving && event->eventType == keyEvent)
    {
        OwlDimension dim = getDimensions();
        int newX = dim.getX();
        int newY = dim.getY();

        // Bepaal minimale en maximale grenzen binnen de parent (desktop)
        int minY = 1; // Houd rekening met menubalk op rij 0
        int maxX = 79;
        int maxY = 23;
        if (getParent() != nullptr)
        {
            OwlDimension pDim = getParent()->getDimensions();
            maxX = std::max(0, pDim.getWidth() - 1);
            maxY = std::max(minY, pDim.getHeight() - 1);
        }

        switch (event->key)
        {
        case kbLeft:
            newX = std::max(0, newX - 1);
            break;
        case kbRight:
            newX = std::min(maxX, newX + 1);
            break;
        case kbUp:
            newY = std::max(minY, newY - 1);
            break;
        case kbDown:
            newY = std::min(maxY, newY + 1);
            break;
        case kbEnter:
        case kbReturn:
        case kbKeyEnter:
            keyboardMoving = false;
            setState(sfDragging, false);
            event->clear();
            return;
        case kbEsc:
            moveTo(origX, origY);
            keyboardMoving = false;
            setState(sfDragging, false);
            event->clear();
            return;
        default:
            event->clear();
            return;
        }

        moveTo(newX, newY);
        event->clear();
        return;
    }

    // 0b. Actieve toetsenbord-resize-modus (Ctrl+R)
    if (keyboardResizing && event->eventType == keyEvent)
    {
        OwlDimension dim = getDimensions();
        int newW = dim.getWidth();
        int newH = dim.getHeight();

        int maxW = 80;
        int maxH = 25;
        if (getParent() != nullptr)
        {
            OwlDimension pDim = getParent()->getDimensions();
            maxW = pDim.getWidth() - dim.getX();
            maxH = pDim.getHeight() - dim.getY();
        }

        switch (event->key)
        {
        case kbLeft:
            newW = std::max(minWidth, newW - 1);
            break;
        case kbRight:
            newW = std::min(maxW, newW + 1);
            break;
        case kbUp:
            newH = std::max(minHeight, newH - 1);
            break;
        case kbDown:
            newH = std::min(maxH, newH + 1);
            break;
        case kbEnter:
        case kbReturn:
        case kbKeyEnter:
            keyboardResizing = false;
            setState(sfResizing, false);
            event->clear();
            return;
        case kbEsc:
            dim.setWidth(origWidth);
            dim.setHeigth(origHeight);
            setDimensions(dim);
            keyboardResizing = false;
            setState(sfResizing, false);
            event->clear();
            return;
        default:
            event->clear();
            return;
        }

        dim.setWidth(newW);
        dim.setHeigth(newH);
        setDimensions(dim);
        event->clear();
        return;
    }

    // 1. Eerst normale afhandeling (controls / TAB)
    OwlWindow::handleEvent(event);
    if (event->eventType == noEvent)
    {
        return;
    }

    // 2. Muisacties (Sluiten, Resizen, Slepen)
    if (event->eventType == mouseEvent)
    {
        OwlDimension dim = getDimensions();
        int screenX = dim.getX();
        int screenY = dim.getY();
        for (OwlWindow* p = getParent(); p != nullptr; p = p->getParent())
        {
            screenX += p->getDimensions().getX();
            screenY += p->getDimensions().getY();
        }

        // Klik op sluitknop [■]
        if (event->mouseAction == mouseDown && dim.getWidth() >= 8 &&
            event->mouseY == screenY &&
            event->mouseX >= screenX + 2 && event->mouseX <= screenX + 4)
        {
            event->clear();
            close();
            return;
        }

        // Klik op rechterbenedenhoek -> start resizen met muis
        if (event->mouseAction == mouseDown &&
            event->mouseX == screenX + dim.getWidth() - 1 &&
            event->mouseY == screenY + dim.getHeight() - 1)
        {
            setState(sfResizing, true);
            event->clear();
            return;
        }

        // Start slepen bij klik ergens anders op de titelbalk
        if (event->mouseAction == mouseDown && event->mouseY == screenY)
        {
            dragging = true;
            dragOffsetX = event->mouseX - dim.getX();
            dragOffsetY = event->mouseY - dim.getY();
            setState(sfDragging, true);
            event->clear();
            return;
        }
    }

    // 3. Toetsenbord sneltoetsen: Sluiten (Alt+W / Ctrl+W), Verplaatsen (Alt+M), Resizen (Ctrl+R)
    if (event->eventType == keyEvent)
    {
        if (event->key == kbAlt('w') || event->key == 0x17)
        {
            event->clear();
            close();
            return;
        }

        if (event->key == kbAlt('m'))
        {
            OwlDimension dim = getDimensions();
            origX = dim.getX();
            origY = dim.getY();
            keyboardMoving = true;
            setState(sfDragging, true);
            event->clear();
            return;
        }

        if (event->key == 0x12) // Ctrl+R
        {
            OwlDimension dim = getDimensions();
            origWidth = dim.getWidth();
            origHeight = dim.getHeight();
            keyboardResizing = true;
            setState(sfResizing, true);
            event->clear();
            return;
        }
    }
}
