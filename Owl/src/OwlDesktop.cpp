//--------------------------------------------------------------------
// File		  : OwlDesktop.cpp
//
// Purpose	  : Implementation for OwlDesktop class
//
// Author	  : Johan den Boer
//
// Created on : 20 mei 2009, 20:27
//--------------------------------------------------------------------

//--------------------------------------------------------------------
#define Uses_OwlDesktop
#define Uses_OwlApplication
#define Uses_OwlWindow
#define Uses_OwlFrameWindow
#define Uses_OwlBackground
#define Uses_OwlMenubar
#define Uses_OwlStatusLine

#include <Owl.h>
#include <algorithm>

using namespace owl;

//--------------------------------------------------------------------
OwlDesktop::OwlDesktop()
    : desktop(0), menuBar(0), statusLine(0), background(0) 
{
    initialize();
}

//--------------------------------------------------------------------
OwlDesktop::~OwlDesktop()
{
    if (menuBar)
    {
        delete menuBar;
        menuBar = 0;
    }
    if (statusLine) 
    { 
        delete statusLine; 
        statusLine = 0; 
    }
    if (desktop)
    {
        delete desktop;
        desktop = 0;
    }
}

//--------------------------------------------------------------------
void OwlDesktop::initialize()
{
    OwlDisplay d;

    lines = d.getLines();
    cols = d.getCols();
    OwlDimension dim;
    dim.setX(0);
    dim.setY(0);
    dim.setHeigth(lines);
    dim.setWidth(cols);

    desktop = new OwlWindow(dim, "Desktop");
    setDefaultPalette(OwlColorPalette{
        COLOR_PAIR(4),              // palBackground (0): blauwe achtergrond
        COLOR_PAIR(4) | A_BOLD,     // palBorder (1): witte border op blauw
        COLOR_PAIR(4) | A_BOLD,     // palText (2): witte tekst op blauw
        COLOR_PAIR(4) | A_BOLD,     // palTitle (3): witte titel op blauw
        cItemsel,                   // palHotText (4)
        COLOR_PAIR(3) | A_BOLD      // palActiveBorder (5): gele border (actief)
        });

    background = new OwlBackground(dim,  ACS_CKBOARD);
    desktop->insert(background);

    OWL_DEBUG("OwlDesktop::initialize lines = " << lines << ", cols = " << cols);
    OWL_DEBUG("Owldesktop initialize completed");
}

//--------------------------------------------------------------------
void OwlDesktop::setMenubar(OwlMenubar* mb)
{
    menuBar = mb;
}

//--------------------------------------------------------------------
void OwlDesktop::setStatusLine(OwlStatusLine* sl)
{
    statusLine = sl;

    int usableHeight = (statusLine != 0 && lines > 1) ? (lines - 1) : lines;

    if (desktop)
    {
        OwlDimension dim = desktop->getDimensions();
        dim.setHeigth(usableHeight);
        desktop->setDimensions(dim);
    }

    if (background)
    {
        OwlDimension bgDim = background->getDimensions();
        bgDim.setHeigth(usableHeight);
        background->setDimensions(bgDim);
    }
}

//--------------------------------------------------------------------
void OwlDesktop::insert(OwlWindow* child)
{
	desktop->insert(child);
}

//--------------------------------------------------------------------
void OwlDesktop::show()
{
    if (desktop)
    {
        desktop->paint();
    }

    if (statusLine)
    {
        statusLine->paint();
    }

    if (menuBar)
    {
        menuBar->paint(); // Altijd als laatste zodat uitklapmenu's overal bovenop staan
    }

    OwlDisplay d;
    d.show();
}

//--------------------------------------------------------------------
void OwlDesktop::selectNext()
{
    if (desktop == 0)
    {
        return;
    }

    for (WL it = desktop->childList.begin(); it != desktop->childList.end(); ++it)
    {
        OwlWindow* win = *it;
        if (win != nullptr &&
            win != desktop->current &&
            win->getState(sfTopLevel) &&
            win->getState(sfSelectable))
        {
            win->select();
            return;
        }
    }
}

//--------------------------------------------------------------------
void OwlDesktop::setFocus(OwlWindow* win)
{
    if (win == nullptr || !win->getState(sfSelectable))
    {
        return;
    }

    // Gebruik hier dezelfde lijstnaam als in OwlDesktop::insert(...) en F6
    auto it = std::find(desktop->childList.begin(), desktop->childList.end(), win);
    if (it == desktop->childList.end())
    {
        return;
    }

    win->select();
}


//--------------------------------------------------------------------
int OwlDesktop::execView(OwlWindow* view, bool autoDelete)
{
    if (!view) return 0;

    view->setState(sfModal, true);
    view->setModalRunning(true);
    insert(view);
    show();

    flushinp();

    OwlEvent event;
    OwlApplication* app = OwlApplication::getInstance();

    while (view->isModalRunning())
    {
        app->getEvent(&event);
        if (event.eventType != noEvent)
        {
            // In OwlDesktop::execView, binnen while (view->isModalRunning()):
            if (event.eventType == mouseEvent)
            {
                OwlWindow* hit = view->handleMouseClick(event.mouseX, event.mouseY);
                if (hit != nullptr)
                {
                    hit->handleEvent(&event);
                    if (event.eventType == commandEvent)
                    {
                        view->handleEvent(&event);
                    }
                }
                else
                {
                    // Vangnet als OwlMessageBox een eigen child-afhandeling of schermco�rdinaten gebruikt
                    view->handleEvent(&event);
                }

                event.clear();
                show();
                continue;
            }
            view->handleEvent(&event);
            event.clear();
            show();
        }
    }

    int result = view->getModalResult();
    desktop->remove(view);
    if (autoDelete)
    {
        delete view;
    }
    show();

    return result;
}

//--------------------------------------------------------------------
int OwlDesktop::desktopHeight() const
{
    return lines;
}

//--------------------------------------------------------------------
int OwlDesktop::desktopWidth() const
{
    return cols;
}

//--------------------------------------------------------------------
void OwlDesktop::handleEvent(OwlEvent* event)
{
    // 0. Als de menubalk openstaat (na F10), krijgt die exclusief het event
    if (menuBar && menuBar->getState(sfSelected))
    {
        if (ignoreNextMenuMouseUp && event->eventType == mouseEvent && event->mouseAction == mouseUp)
        {
            ignoreNextMenuMouseUp = false;
            event->clear();
            return;
        }
        if (event->eventType == mouseEvent && event->mouseAction == mouseDown)
        {
            ignoreNextMenuMouseUp = false;
        }

        menuBar->handleEvent(event);
        if (menuBar->getState(sfSelected) || event->eventType == noEvent)
        {
            return;
        }
    }

    // 0b
    if (event->eventType == mouseEvent)
    {
        // 1a. Actieve resize-operatie heeft voorrang
        if (resizingWindow != nullptr)
        {
            auto it = std::find(desktop->childList.begin(), desktop->childList.end(), resizingWindow);
            if (it == desktop->childList.end())
            {
                resizingWindow = nullptr;
                event->clear();
                return;
            }

            int minW = 10;
            int minH = 4;
            if (OwlFrameWindow* fw = dynamic_cast<OwlFrameWindow*>(resizingWindow))
            {
                minW = fw->getMinWidth();
                minH = fw->getMinHeight();
            }

            OwlDimension dim = resizingWindow->getDimensions();
            int maxBottomY = (statusLine != nullptr) ? (lines - 2) : (lines - 1);
            int maxRightX = cols - 1;

            if (event->mouseAction == mouseMove)
            {
                int clampedX = std::max(dim.getX() + minW - 1, std::min(maxRightX, event->mouseX));
                int clampedY = std::max(dim.getY() + minH - 1, std::min(maxBottomY, event->mouseY));

                dim.setWidth(clampedX - dim.getX() + 1);
                dim.setHeigth(clampedY - dim.getY() + 1);

                resizingWindow->setDimensions(dim);
                event->clear();
                show(); // Direct scherm verversen tijdens het resizen
                return;
            }
            if (event->mouseAction == mouseUp)
            {
                resizingWindow->setState(sfResizing, false);
                resizingWindow = nullptr;
                event->clear();
                show();
                return;
            }
            event->clear();
            return;
        }
        // 1. Actieve sleep-operatie heeft altijd voorrang
        if (draggingWindow != nullptr)
        {
            // Controleer of het venster nog op de desktop staat
            auto it = std::find(desktop->childList.begin(), desktop->childList.end(), draggingWindow);
            if (it == desktop->childList.end())
            {
                draggingWindow = nullptr;
                event->clear();
                return;
            }
            if (event->mouseAction == mouseMove)
            {
                int minY = (menuBar != nullptr) ? 1 : 0;
                int maxY = (statusLine != nullptr) ? (lines - 2) : (lines - 1);
                int newX = std::max(0, std::min(cols - 1, event->mouseX - dragOffsetX));
                int newY = std::max(minY, std::min(maxY, event->mouseY - dragOffsetY));

                draggingWindow->moveTo(newX, newY);
                event->clear();
                show(); // Direct scherm verversen tijdens het slepen
                return;
            }
            if (event->mouseAction == mouseUp)
            {
                //int minY = (menuBar != nullptr) ? 1 : 0;
                //int maxY = (statusLine != nullptr) ? (lines - 2) : (lines - 1);
                //int newX = std::max(0, std::min(cols - 1, event->mouseX - dragOffsetX));
                //int newY = std::max(minY, std::min(maxY, event->mouseY - dragOffsetY));

                draggingWindow->setState(sfDragging, false);
                draggingWindow = nullptr;
                event->clear();
                return;
            }
            event->clear();
            return;
        }
        // 2. Niet aan het slepen? Negeer losse muisbewegingen en mouseUp
        if (event->mouseAction != mouseDown)
        {
            event->clear();
            return;
        }

        if (menuBar && event->mouseY == 0)
        {
            menuBar->handleEvent(event);
            if (event->eventType == mouseEvent)
            {
                event->clear();
            }
            return;
        }
        if (statusLine && event->mouseY >= lines - 1)
        {
            statusLine->handleEvent(event);
            if (event->eventType == keyEvent && menuBar)
            {
                if (event->key == kbF10)
                {
                    ignoreNextMenuMouseUp = true;
                }
                menuBar->handleEvent(event);
            }
            if (event->eventType == mouseEvent)
            {
                event->clear();
            }
            return;
        }

        if (desktop)
        {
            OwlWindow* hit = desktop->handleMouseClick(event->mouseX, event->mouseY);
            if (hit != nullptr)
            {
                int clickX = event->mouseX;
                int clickY = event->mouseY;

                hit->handleEvent(event);

                // Als hit zichzelf in resize-modus heeft gezet (op de rechterbenedenhoek geklikt)
                if (hit->getState(sfResizing))
                {
                    resizingWindow = hit;
                }
                // Als hit zichzelf in drag-modus heeft gezet (op de titelbalk geklikt)
                else if (hit->getState(sfDragging))
                {
                    draggingWindow = hit;
                    OwlDimension dim = hit->getDimensions();
                    dragOffsetX = clickX - dim.getX();
                    dragOffsetY = clickY - dim.getY();
                }

                if (event->eventType == mouseEvent)
                {
                    event->clear();
                }
            }
        }
        return;
    }

    // 1. Stuur het event eerst naar het actieve venster op de desktop
    if (desktop)
    {
        desktop->handleEvent(event);
    }

    // 2. Als het event nog niet is afgehandeld (bijv. F10 of Alt-sneltoets), geef het aan de menubalk
    if (event->eventType != noEvent && menuBar)
    {
        menuBar->handleEvent(event);
    }

    // 3. Als het event nog steeds niet is afgehandeld (bijv. F1/F3/Alt+X), geef het aan de statusbalk
    if (event->eventType != noEvent && statusLine)
    {
        statusLine->handleEvent(event);
    }
}

//--------------------------------------------------------------------
void OwlDesktop::setDefaultPalette(const OwlColorPalette& pal)
{
    if (desktop != 0)
    {
        desktop->setPalette(pal);
    }
}

//--------------------------------------------------------------------
const OwlColorPalette& OwlDesktop::getDefaultPalette() const
{
    static const OwlColorPalette emptyPalette;
    if (desktop != 0)
    {
        return desktop->getPalette();
    }
    return emptyPalette;
}
