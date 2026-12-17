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

#include <Owl.h>
#include <cctype>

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
void OwlApplication::initialize() throw (OwlException)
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
void OwlApplication::getEvent(OwlEvent* event)
{
    event->clear();

    OwlDisplay d;
    int ch = d.getKey();

    if (ch == ERR)
    {
        return;
    }

#ifdef PDCURSES
    if (ch >= ALT_A && ch <= ALT_Z)
    {
        ch = kbAlt(static_cast<char>('a' + (ch - ALT_A)));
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
    // 0. Als de menubalk open/geselecteerd is (bijv. na F10), krijgt die als eerste het event
    if (menuBar != 0 && (menuBar->getState(sfSelected) || menuBar->getState(sfFocused)))
    {
        menuBar->handleEvent(event);
        if (event->eventType == noEvent)
        {
            return;
        }
    }

    // 1. Geef het event aan de desktop (die het doorgeeft aan menuBar en windows)
    if (deskTop)
    {
        deskTop->handleEvent(event);
    }

    // 2. Vang onverwerkte events op applicatieniveau op
    if (event->eventType == keyEvent)
    {
        if (event->key == kbEsc)
        {
            running = false;
            event->clear();
        }
    }
    else if (event->eventType == commandEvent)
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
