//-----------------------------------------------------------------------------------
// Program    : OwlApplication.cpp
//
// Doel       : Implementation for OwlApplication class
//
// Author     : Johan den Boer
//
// Created on : 20 mei 2009, 20:27
//-----------------------------------------------------------------------------------

//-----------------------------------------------------------------------------------
#define Uses_OwlApplication
#define Uses_OwlEnvironment
#define Uses_OwlMenubar
#define Uses_OwlEvent
#define Uses_OwlDialog
#define Uses_OwlStatusLine

#include <Owl.h>
#include <cctype>
#include <algorithm>

using namespace owl;

OwlApplication* OwlApplication::instance = 0;

//-----------------------------------------------------------------------------------
OwlApplication::OwlApplication(OwlEnvironment* env)
               : env(env), menuBar(0)
{
    initialize();
}

//-----------------------------------------------------------------------------------
OwlApplication::~OwlApplication()
{
    if (deskTop)
    {
        delete deskTop;
    }
    OwlDisplay::terminate();
    OWL_DEBUG("OwlApplication::~OwlApplication - shutdown");
}

//-----------------------------------------------------------------------------------
void OwlApplication::initialize()
{
    if (instance == 0)
    {
        // Initialize logging system
        OwlLogger::getLogger()->initialize(env->loglevel, env->logfile);

        // Initialize desktop
        OwlDisplay::init();
        deskTop = new OwlDesktop();

        instance = this;
        OWL_DEBUG("OwlApplication::initialize completed");
    } else
    {
        OWL_ERROR("OwlApplication::initialize - Application already initialized");
        throw OwlException("Application already initialized");
    }
}

//-----------------------------------------------------------------------------------
OwlEnvironment* OwlApplication::getEnvironment() const
{
    return env;
}

//-----------------------------------------------------------------------------------
OwlApplication* OwlApplication::getInstance()
{
    return instance;
}

//-----------------------------------------------------------------------------------
int OwlApplication::run()
{
    initMainWindow();
    deskTop->show();

    running = true;
    OwlEvent event;

    while (running)
    {
        getEvent(&event);

        if (event.eventType != noEvent)
        {
            handleEvent(&event);

            // Teken opnieuw als het event is afgehandeld OF als een onverwerkt commandEvent overblijft
            if (event.eventType == noEvent || event.eventType == commandEvent)
            {
                event.clear();
                deskTop->show();
            }
        }
    }
    return 0;
}

//-----------------------------------------------------------------------------------
void OwlApplication::putEvent(const OwlEvent& event)
{
    if (event.eventType != noEvent)
    {
        eventQueue.push_back(event);
    }
}

//-----------------------------------------------------------------------------------
void OwlApplication::putCommand(int command, OwlWindow* target)
{
    if (command == 0)
    {
        return;
    }

    OwlEvent ev;
    ev.clear();
    ev.eventType = commandEvent;
    ev.command = command;
    ev.target = target;
    putEvent(ev);
}

//-----------------------------------------------------------------------------------
void OwlApplication::removeEventsForTarget(const OwlWindow* target)
{
    if (target == nullptr)
    {
        return;
    }

    eventQueue.erase(
        std::remove_if(
            eventQueue.begin(),
            eventQueue.end(),
            [target](const OwlEvent& ev)
    {
        return ev.target == target;
    }
        ),
        eventQueue.end()
    );
}

//-----------------------------------------------------------------------------------
void OwlApplication::getEvent(OwlEvent* event)
{
    event->clear();

    if (!eventQueue.empty())
    {
        *event = eventQueue.front();
        eventQueue.pop_front();
        return;
    }

    OwlDisplay d;

#ifdef _WIN32
    if (deskTop != nullptr && (deskTop->isDragging() || deskTop->isResizing()))
    {
        while (deskTop != nullptr && (deskTop->isDragging() || deskTop->isResizing()))
        {
            int mx = 0, my = 0;
            bool buttonDown = false;
            if (d.pollMouseDrag(mx, my, buttonDown))
            {
                event->eventType = mouseEvent;
                event->mouseX = mx;
                event->mouseY = my;
                event->mouseAction = buttonDown ? mouseMove : mouseUp;
                return;
            }
            napms(10); // Wacht 10 ms en kijk opnieuw, zonder ooit het blokkerende d.getKey() in te gaan!
        }
    }
#endif

    int ch = d.getKey();

    if (ch == ERR)
    {
        return;
    }

    if (ch == KEY_MOUSE)
    {
        int mx = 0;
        int my = 0;
        int action = mouseNone;
        if (d.getMouseEvent(mx, my, action))
        {
            event->eventType = mouseEvent;
            event->mouseX = mx;
            event->mouseY = my;
            event->mouseAction = action;
        }
        return;
    }

#ifdef PDCURSES
    if (ch >= ALT_A && ch <= ALT_Z)
    {
        ch = kbAlt(static_cast<char>('a' + (ch - ALT_A)));
        if (ch >= ALT_A && ch <= ALT_Z)
        {
            ch = kbAlt(static_cast<char>('a' + (ch - ALT_A)));
        }
#ifdef KEY_STAB
        else if (ch == KEY_STAB)
        {
            ch = kbShiftTab;
        }
#endif    
    }
#else
    if (ch == kbEsc)
    {
        nodelay(stdscr, TRUE);
        int nextCh = getch();
        nodelay(stdscr, FALSE);

        if (nextCh != ERR && isalpha(nextCh))
        {
            ch = kbAlt(static_cast<char>(nextCh));
        }
        else if (nextCh != ERR)
        {
            ungetch(nextCh);
        }
    }
#endif

    event->eventType = keyEvent;
    event->key = ch;
}

//-----------------------------------------------------------------------------------
void OwlApplication::handleEvent(OwlEvent* event)
{
    // Direct geadresseerd event (bijv. via putCommand(cmd, target))
    if (event->target != nullptr)
    {
        OwlWindow* target = event->target;
        event->target = nullptr;
        target->handleEvent(event);
        if (event->eventType == noEvent)
        {
            return;
        }
    }

    // 0. Als de menubalk open/geselecteerd is (bijv. na F10), krijgt die als eerste het event
    if (menuBar != 0 && (menuBar->getState(sfSelected) || menuBar->getState(sfFocused)))
    {
        if (ignoreNextMenuMouseUp && event->eventType == mouseEvent)
        {
            if (event->mouseAction == mouseMove)
            {
                event->clear();
                return;
            }
            if (event->mouseAction == mouseUp)
            {
                ignoreNextMenuMouseUp = false;
                event->clear();
                return;
            }
        }
        ignoreNextMenuMouseUp = false;

        menuBar->handleEvent(event);
        if (event->eventType == noEvent)
        {
            return;
        }
    }

    // 1. Geef het event aan de desktop (die het doorgeeft aan menuBar, statusLine en windows)
    if (deskTop)
    {
        bool menuWasClosed = (menuBar != 0 && !menuBar->getState(sfSelected) && !menuBar->getState(sfFocused));
        bool wasMouseDown = (event->eventType == mouseEvent && event->mouseAction == mouseDown);

        deskTop->handleEvent(event);

        // Als het menu zojuist door een muisklik (bijv. op F10 in de statusbalk) is geopend:
        if (wasMouseDown && menuWasClosed && menuBar != 0 &&
            (menuBar->getState(sfSelected) || menuBar->getState(sfFocused)))
        {
            ignoreNextMenuMouseUp = true;
        }
    }

    // 2. Vang onverwerkte events op applicatieniveau op
    if (event->eventType == keyEvent)
    {
        if (event->key == kbEsc)
        {
            running = false;
            event->clear();
        }
    } else if (event->eventType == commandEvent)
    {
        if (event->command == 999)
        {
            running = false;
            event->clear();
        }
    }
}

//-----------------------------------------------------------------------------------
void OwlApplication::processEvent()
{

}

//-----------------------------------------------------------------------------------
void OwlApplication::initMainWindow()
{
    menuBar = initMenubar();
    if (menuBar != 0)
    {
        deskTop->setMenubar(menuBar);
    }
    statusLine = initStatusLine();
    if (statusLine != 0)
    {
        deskTop->setStatusLine(statusLine);
    }
}

//-----------------------------------------------------------------------------------
OwlDesktop* OwlApplication::getDesktop()
{
    return deskTop;
}

//-----------------------------------------------------------------------------------
OwlMenubar* OwlApplication::initMenubar()
{
	return 0;
}

//-----------------------------------------------------------------------------------
OwlStatusLine* OwlApplication::initStatusLine()
{
    return 0;
}

//-----------------------------------------------------------------------------------
int OwlApplication::execDialog(OwlDialog* dlg, void* rec, std::function<void()> onOk)
{
    if (!dlg)
    {
        return 0;
    }

    if (rec != nullptr)
    {
        dlg->setRecord(rec);
    }

    int result = deskTop->execView(dlg, false);

    if (result == cmOK)
    {
        if (rec != nullptr)
        {
            dlg->getRecord(rec);
        }
        if (onOk != nullptr)
        {
            onOk();
        }
    }

    delete dlg;
    return result;
}
