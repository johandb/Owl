//-----------------------------------------------------------------------------------
// Program    : OwlTest.cpp
//
// Purpose    : Test program Owl
//
// Author     : Johan den Boer
//
// Created on : 13 februari 2016, 20:27
//-----------------------------------------------------------------------------------

#define Uses_OwlConfig
#define Uses_OwlLogger
#define Uses_OwlApplication
#define Uses_OwlEnvironment
#define Uses_OwlFrameWindow
#define Uses_OwlMenubar
#define Uses_OwlEvent
#define Uses_OwlMessageBox
#define Uses_OwlLabel
#define Uses_OwlInputLine
#define Uses_OwlButton

#include <Owl.h>

using namespace owl;

// Hoofdmenu's (worden gebruikt voor het openen van het submenu, niet als klikbaar commando)
const int cmFile = 1;
const int cmEdit = 5;
const int cmHelp = 8;

// Menu-items (deze vuren een commandEvent af)
const int cmFileOpen = 2;
const int cmChangeDir = 3;
const int cmExit = 4;
const int cmCopy = 6;
const int cmDelete = 7;
const int cmAbout = 9;

// Button values
const int cmShowGreeting = 20;

class MyApp : public OwlApplication
{
public :
	MyApp(OwlEnvironment* env);
	virtual ~MyApp();

	virtual OwlMenubar* initMenubar();
	virtual void handleEvent(OwlEvent* event) override;
	void init();

private:
	OwlInputLine* nameInput;
	OwlInputLine* cityInput;
};

MyApp::MyApp(OwlEnvironment* env)
	  : OwlApplication(env)
{
	nameInput = new OwlInputLine(12, 2, 22);
	nameInput->setData("Johan");

	cityInput = new OwlInputLine(12, 4, 22);
	cityInput->setData("Rotterdam");
}

MyApp::~MyApp()
{
}

void MyApp::handleEvent(OwlEvent* event)
{
	// 1. Laat de basisklasse (OwlApplication) het event eerst verwerken.
	//    Dit stuurt het event door naar de desktop en de menubalk.
	OwlApplication::handleEvent(event);

	// 2. Controleer of er een commando-event is teruggekomen (bijv. na Enter of sneltoets in het menu)
	if (event->eventType == commandEvent)
	{
		switch (event->command)
		{
		case cmExit: // Commando 4 ("E~x~it")

			running = false; // Stopt de while-lus in OwlApplication::run()
			event->clear();
			break;

		case cmFileOpen: // Commando 2 ("~O~pen...")
			messageBox("Info", "Open File is nog niet geimplementeerd.");
			event->clear();
			break;

		case cmChangeDir:
			messageBox("Info", "Change dir is nog niet geimplementeerd.");
			event->clear();
			break;

		case cmShowGreeting:
			messageBox("Invoer", nameInput->getData() + " - " + cityInput->getData());
			event->clear();
			break;

		case cmAbout: // Commando 9 ("~A~bout...")
			messageBox("About Owl", "Owl TUI Framework v1.0");
			OWL_DEBUG("Menu actie: About gekozen");
			event->clear();
			break;
		}
	}
}

OwlMenubar* MyApp::initMenubar()
{
	OwlSubMenu& sub1 =
		*new OwlSubMenu("~F~ile", cmFile) +
		*new OwlMenuItem("~O~pen...", cmFileOpen) +
		*new OwlMenuItem("~C~hange dir...", cmChangeDir) +
		newLine() +
		*new OwlMenuItem("E~x~it", cmExit);

	OwlSubMenu& sub2 =
		*new OwlSubMenu("~E~dit", cmEdit) +
		*new OwlMenuItem("~C~opy...", cmCopy) +
		*new OwlMenuItem("~D~elete...", cmDelete);

	OwlSubMenu& sub3 =
		*new OwlSubMenu("~H~elp", cmHelp) +
		*new OwlMenuItem("~A~bout...", cmAbout);

	OwlMenubar* menuBar = new OwlMenubar(sub1 + sub2 + sub3);
	return menuBar;
}

void MyApp::init()
{
	OwlDesktop* deskTop = OwlApplication::getInstance()->getDesktop();

	OwlFrameWindow* mainWindow = new OwlFrameWindow(3, 3, 10, 40, "Main");

	mainWindow->insert(new OwlLabel(2, 2, "~N~aam:", nameInput));
	mainWindow->insert(nameInput);
	mainWindow->insert(new OwlLabel(2, 4, "~S~tad:", cityInput));
	mainWindow->insert(cityInput);
	mainWindow->insert(new OwlButton(12, 6, 12, "~T~oon", cmShowGreeting, true));

	deskTop->insert(mainWindow);

}

int main()
{
	OwlConfig cfg("owl.properties");

	OwlEnvironment env;
	env.logfile = cfg.getProperty("logfile");
	env.loglevel = OwlDebug;

	MyApp app(&env);
	app.init();
	app.run();

    return 0;
}

