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
#define Uses_OwlBackground
#define Uses_OwlMenubar

#include <Owl.h>

using namespace owl;

//--------------------------------------------------------------------
OwlDesktop::OwlDesktop()
    : desktop(0), menuBar(0)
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
	desktop->insert(new OwlBackground(dim, ACS_BOARD));

    OWL_DEBUG("OwlDesktop::initialize lines = " << lines << ", cols = " << cols);
    OWL_DEBUG("Owldesktop initialize completed");
}

//--------------------------------------------------------------------
void OwlDesktop::setMenubar(OwlMenubar* mb)
{
    menuBar = mb;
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
        desktop->paint(); // 1. Tekent eerst de achtergrond en alle vensters
    }

    if (menuBar)
    {
        menuBar->paint(); // 2. Tekent altijd als laatste de menubalk + submenu's erbovenop
    }

    OwlDisplay d;
    d.show();             // 3. Roept één keer refresh() aan voor het hele scherm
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
        menuBar->handleEvent(event);
        if (!menuBar->getState(sfSelected) && event->eventType == noEvent)
        {
            return;
        }
        if (menuBar->getState(sfSelected))
        {
            return;
        }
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
}

