//-----------------------------------------------------------------------------------
// Program    : OwlTest2.cpp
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
#define Uses_OwlWindow
#define Uses_OwlLabel

#include <Owl.h>

using namespace owl;

class OwlTest2 : public OwlApplication
{
public:
	OwlTest2(OwlEnvironment* env);
	virtual ~OwlTest2();

	void init();
};

OwlTest2::OwlTest2(OwlEnvironment* env)
	: OwlApplication(env)
{
}

OwlTest2::~OwlTest2()
{
}

void OwlTest2::init()
{
	OwlWindow* mainWindow = new OwlWindow(0, 0, LINES, COLS, "Main");

	OwlColorPalette pal;
	pal.setWindowColors(cBlue); // Achtergrond blauw, tekst wit, label-hotkey ROOD op blauw!
	pal.set(palActiveBorder, OwlDisplay::makeColor(cYellow, cBlue, aBold));

	mainWindow->setPalette(pal);
	OwlLabel* txt = new OwlLabel(2, 2, "Welkom bij ~O~wlTest2");
	mainWindow->insert(txt);

	OwlDesktop* deskTop = OwlApplication::getInstance()->getDesktop();
	deskTop->insert(mainWindow);
}


int OwlTestApp2()
{
	OwlConfig cfg("owl.properties");
	OwlEnvironment env;
	env.logfile = cfg.getProperty("logfile");
	env.loglevel = OwlDebug;
	OwlTest2 app(&env);
	app.init();
	app.run();
	return 0;
}
