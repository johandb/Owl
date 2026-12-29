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
#define Uses_OwlInputLine
#define Uses_OwlButton
#define Uses_OwlMessageBox
#define Uses_OwlMenubar
#define Uses_OwlStatusLine

#include <Owl.h>
#include "ArticleView.h"
#include <cstdlib>

using namespace owl;

const int cmFile = 1;

class ArticleView;

class OwlTest3 : public OwlApplication
{
public:
	OwlTest3(OwlEnvironment* env);
	virtual ~OwlTest3();

	void init();
	void authenticate();
	void stop();
	int openShell();

	void showArticles();

private:
	OwlInputLine* username;
	OwlInputLine* password;
	OwlWindow* mainWindow;
};

OwlTest3::OwlTest3(OwlEnvironment* env)
	: OwlApplication(env)
{
}

OwlTest3::~OwlTest3()
{
}

void OwlTest3::init()
{
	int startCol = (COLS - 46) / 2;
	int startRow = 3;
	mainWindow = new OwlWindow(0, 0, LINES, COLS, "Main");

	OwlColorPalette pal;
	pal.setWindowColors(cBlue); // Achtergrond blauw, tekst wit, label-hotkey ROOD op blauw!
	pal.set(palActiveBorder, OwlDisplay::makeColor(cYellow, cBlue, aBold));

	mainWindow->setPalette(pal);

	OwlLabel* l1 = new OwlLabel(startCol, startRow, " OOOOOOOOOO     WWW           WWW   LLL");
	OwlLabel* l2 = new OwlLabel(startCol, startRow + 1, "OOOO    OOOO    WWW           WWW   LLL");
	OwlLabel* l3 = new OwlLabel(startCol, startRow + 2, "OOOO    OOOO    WWW           WWW   LLL");
	OwlLabel* l4 = new OwlLabel(startCol, startRow + 3, "OOOO    OOOO    WWW           WWW   LLL");
	OwlLabel* l5 = new OwlLabel(startCol, startRow + 4, "OOOO    OOOO    WWW    WWW    WWW   LLL");
	OwlLabel* l6 = new OwlLabel(startCol, startRow + 5, "OOOO    OOOO    WWW   WWWWW   WWW   LLL");
	OwlLabel* l7 = new OwlLabel(startCol, startRow + 6, "OOOO    OOOO    WWWWWWW   WWWWWWW   LLLL");
	OwlLabel* l8 = new OwlLabel(startCol, startRow + 7, " OOOOOOOOOO      WWWWW     WWWWW    LLLLLLLLLLLLL");

	OwlLabel* m1 = new OwlLabel(startCol + 16, startRow + 10, "Hello new user");
	OwlLabel* m2 = new OwlLabel(startCol - 8, startRow + 12, "Please identify yourself by supplying the following information");
	OwlLabel* m3 = new OwlLabel(startCol + 12, startRow + 14, "and press ~L~ogin to logon");

	OwlLabel* m4 = new OwlLabel(startCol, startRow + 16, "Username :");
	username = new OwlInputLine(startCol + 12, startRow + 16, 28);
	OwlLabel* m5 = new OwlLabel(startCol, startRow + 18, "Password :");
	password = new OwlInputLine(startCol + 12, startRow + 18, 28, 28, InputMode::Password);
	password->setOnEnter(this, &OwlTest3::authenticate);
	username->setOnEnter(password, &OwlInputLine::select);

	OwlButton* loginButton = new OwlButton(startCol + 18, startRow + 20, 10, "~L~ogin", this, &OwlTest3::authenticate);

	mainWindow->insert(l1);
	mainWindow->insert(l2);
	mainWindow->insert(l3);
	mainWindow->insert(l4);
	mainWindow->insert(l5);
	mainWindow->insert(l6);
	mainWindow->insert(l7);
	mainWindow->insert(l8);
	mainWindow->insert(m1);
	mainWindow->insert(m2);
	mainWindow->insert(m3);
	mainWindow->insert(m4);
	mainWindow->insert(m5);
	mainWindow->insert(username);	
	mainWindow->insert(password);
	mainWindow->insert(loginButton);

	OwlDesktop* deskTop = OwlApplication::getInstance()->getDesktop();
	deskTop->insert(mainWindow);
}

void OwlTest3::authenticate()
{
	std::string user = username->getData();
	std::string pass = password->getData();
	if (user == "admin" && pass == "password")
	{
		messageBox("Authentication", "Login successful!");
		mainWindow->close();
		mainWindow = nullptr;
		username = nullptr;
		password = nullptr;

		OwlSubMenu& sub1 =
			*new OwlSubMenu("~F~ile", cmFile) +
			*new OwlMenuItem("DOS ~s~hell", this, &OwlTest3::openShell) +
			newLine() +
			*new OwlMenuItem("E~x~it", this, &OwlTest3::stop);

		OwlSubMenu& sub2 =
			*new OwlSubMenu("~A~rticles", 0) +
			*new OwlMenuItem("~V~iew articles ...", this, &OwlTest3::showArticles) +
			*new OwlMenuItem("~N~ew ...", this, &OwlTest3::openShell);

			menuBar = new OwlMenubar(sub1 + sub2);
		getDesktop()->setMenubar(menuBar);

		statusLine = new OwlStatusLine(getDesktop()->desktopHeight() - 1, getDesktop()->desktopWidth(), {
				OwlStatusItem("~F10~ Menu", kbF10, 0),
				OwlStatusItem("~Alt+X~ Exit", 'x', this, &OwlTest3::stop)
			});
		getDesktop()->setStatusLine(statusLine);
	}
	else
	{
		messageBox("Authentication", "Invalid username or password.", OwlMessageMode::msgError);
	}
}

void OwlTest3::showArticles()
{
	ArticleView* artView = new ArticleView(0, 1, LINES - 2, COLS, "Articles");
	getDesktop()->execView(artView);
}

void OwlTest3::stop()
{
	running = false;
}

int OwlTest3::openShell()
{
	// 1. Huidige curses-terminalstatus opslaan en tijdelijk verlaten
	def_prog_mode();
	endwin();

	// 2. OS-specifieke shell bepalen en starten
#ifdef _WIN32
	std::string shellCmd = "cmd.exe";
	char* comspec = nullptr;
	size_t len = 0;
	if (_dupenv_s(&comspec, &len, "COMSPEC") == 0 && comspec != nullptr)
	{
		if (comspec[0] != '\0')
		{
			shellCmd = comspec;
		}
		std::free(comspec);
	}
#else
	const char* shellEnv = std::getenv("SHELL");
	std::string shellCmd = (shellEnv != nullptr && shellEnv[0] != '\0')
		? shellEnv
		: "/bin/sh";
#endif
	int exitCode = std::system(shellCmd.c_str());

	// 3. Curses-terminalmodus herstellen (inclusief muisinvoer)
	reset_prog_mode();
	keypad(stdscr, TRUE);
	noecho();
	curs_set(0);

#ifdef NCURSES_MOUSE_VERSION
	mousemask(ALL_MOUSE_EVENTS | REPORT_MOUSE_POSITION, nullptr);
#endif

	// Forceer volledige heropbouw van het fysieke scherm (wis shell-resten)
	clearok(curscr, TRUE);
	redrawwin(stdscr);
	werase(stdscr);
	refresh();

	// 4. Volledige Owl-desktop opnieuw tekenen
	if (OwlApplication* app = OwlApplication::getInstance())
	{
		if (OwlDesktop* dt = app->getDesktop())
		{
			dt->show();
		}
	}
	doupdate();

	return exitCode;
}

int OwlTestApp3()
{
	OwlConfig cfg("owl.properties");
	OwlEnvironment env;
	env.logfile = cfg.getProperty("logfile");
	env.loglevel = OwlDebug;
	OwlTest3 app(&env);
	app.init();
	app.run();
	return 0;
}
