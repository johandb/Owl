//-----------------------------------------------------------------------------------
// Program    : OwlTest1.cpp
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
#define Uses_OwlValidator
#define Uses_OwlList
#define Uses_OwlComboBox
#define Uses_OwlButton
#define Uses_OwlDialog
#define Uses_OwlCheckBox
#define Uses_OwlRadioButtonGroup
#define Uses_OwlTable
#define Uses_OwlStatusLine
#define Uses_OwlFileDialog
#define Uses_OwlEditor
#define Uses_OwlCalendar

#include <cstddef>
#include <cstring>
#include <cstdlib>

#include <Owl.h>
#include <OwlBtree.h>

#ifdef _WIN32
#   include <curses.h>
#else
#   include <ncurses.h>
#endif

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
const int cmTableDemo = 10;
const int cmComboDemo = 11;
const int cmDosShell = 12;
const int cmCalendar = 13;

const int cmBrowse = 30;

// Button values
const int cmShowGreeting = 20;

struct OpenFileData
{
	std::string fileName;
	std::string filter;
	std::vector<std::string> selectedCities;
};

struct SettingsData
{
	bool readOnly;
	int sortMode;
	std::string folder;
};


struct KlantRecord
{
	char id[8];
	char naam[20];
	char stad[20];
};

template <size_t N>
std::string fieldToString(const char(&field)[N])
{
	return std::string(field, ::strnlen(field, N));
}


class OwlTest1 : public OwlApplication
{
public:
	OwlTest1(OwlEnvironment* env);
	virtual ~OwlTest1();

	virtual OwlMenubar* initMenubar();
	virtual OwlStatusLine* initStatusLine();
	virtual void handleEvent(OwlEvent* event) override;
	void init();

	int openFile(const std::string& defaultFilter);
	void handleOpenFile();
	void newFile(std::string msg);
	void showGreeting();
	void cmOk(OwlDialog* dlg);

	int openShell();

	void cmSettingsOk(OwlDialog* dlg, SettingsData* settings);
	void showSettingsResult(const SettingsData* settings);

private:
	OwlInputLine* nameInput;
	OwlInputLine* cityInput;
};

OwlTest1::OwlTest1(OwlEnvironment* env)
	: OwlApplication(env)
{
	nameInput = new OwlInputLine(12, 2, 22);
	nameInput->setData("Johan");

	cityInput = new OwlInputLine(12, 4, 22);
	cityInput->setData("Rotterdam");
}

OwlTest1::~OwlTest1()
{
}

void OwlTest1::handleEvent(OwlEvent* event)
{
	OwlApplication::handleEvent(event);

	if (event->eventType == commandEvent)
	{
		switch (event->command)
		{
		case cmExit: // Commando 4 ("E~x~it")

			running = false; // Stopt de while-lus in OwlApplication::run()
			event->clear();
			break;

		case cmChangeDir:
		{
			SettingsData settings;
			settings.readOnly = false;
			settings.sortMode = 1;
			settings.folder = "C:\\Workspace";

			OwlDialog* dlg = new OwlDialog(14, 44, "Instellingen");
			OwlCheckBox* readOnlyBox = new OwlCheckBox(2, 2, "Alleen-~l~ezen", settings.readOnly);
			OwlRadioButtonGroup* sortGroup = new OwlRadioButtonGroup(
				2, 4, 24,
				{ "~N~aam", "~D~atum", "~G~rootte" },
				settings.sortMode
			);
			OwlInputLine* folderInput = new OwlInputLine(12, 8, 28);
			folderInput->setValidator(new OwlRequiredValidator("Mapnaam mag niet leeg zijn!"));

			dlg->insert(readOnlyBox);
			dlg->insert(sortGroup);
			dlg->insert(new OwlLabel(2, 8, "~M~ap:", folderInput));
			dlg->insert(folderInput);
			dlg->insert(new OwlButton(8, 10, 11, "~O~K", cmOK, true));
			dlg->insert(new OwlButton(23, 10, 12, "~C~ancel", cmCancel));

			execDialog(dlg, &settings, this, &OwlTest1::showSettingsResult);

			event->clear();
			break;
		}

		case cmCalendar:
		{
			OwlFrameWindow* calWin = new OwlFrameWindow(10, 4, 11, 28, "Kalender");
			calWin->setMinSize(28, 11);

			OwlCalendar* calendar = new OwlCalendar(2, 1); // Start automatisch op vandaag
			calendar->setOnSelect([this](const OwlDate& d)
			{
				char buf[32];
				std::snprintf(buf, sizeof(buf), "%02d-%02d-%04d", d.day, d.month, d.year);
				messageBox("Datum gekozen", buf);
			});

			calWin->insert(calendar);
			OwlDesktop* deskTop = getDesktop();
			deskTop->insert(calWin);
			event->clear();
			break;
		}

		case cmTableDemo:
		{
			int selectedRow = 0;

			OwlDialog* dlg = new OwlDialog(13, 44, "Tabel demo");
			OwlTable* table = new OwlTable(2, 2, 38, 7);

			table->setColumns({
				{ "ID", 4 },
				{ "Naam", 14 },
				{ "Stad", 14 },
				{ "Land", 12 },
				{ "Opmerking", 20 }
				});

			table->setRows({
				{ "1", "Johan", "Rotterdam", "Nederland", "Ontwikkelaar OwlLib" },
				{ "2", "Sanne", "Amsterdam", "Nederland", "UI en menu test" },
				{ "3", "Bram", "Utrecht", "Nederland", "Horizontaal scroll" },
				{ "4", "Lotte", "Den Haag", "Nederland", "Verticaal scroll" },
				{ "5", "Daan", "Eindhoven", "Nederland", "Record koppeling" },
				{ "6", "Emma", "Groningen", "Nederland", "Zesde rij" },
				{ "7", "Milan", "Tilburg", "Nederland", "Zevende rij" },
				{ "8", "Julia", "Almere", "Nederland", "Achtste rij" },
				{ "9", "Sem", "Breda", "Nederland", "Negende rij" },
				{ "10", "Tess", "Nijmegen", "Nederland", "Tiende rij" }
				});

			table->setOnActivate([this](int row, int col, const std::string& cell)
			{
				messageBox(
					"Cel gekozen",
					"Rij " + std::to_string(row) + ", kolom " + std::to_string(col) + ": " + cell
				);
			});

			dlg->insert(table);
			dlg->insert(new OwlButton(8, 10, 11, "~O~K", cmOK, true));
			dlg->insert(new OwlButton(23, 10, 12, "~C~ancel", cmCancel));

			int result = execDialog(dlg, &selectedRow);
			if (result == cmOK)
			{
				messageBox("Gekozen rij", "Index: " + std::to_string(selectedRow));
			}
			event->clear();
			break;
		}

		case cmComboDemo:
		{
			const std::vector<std::string> cities = {
				"Amsterdam",
				"Rotterdam",
				"Utrecht",
				"Den Haag",
				"Eindhoven",
				"Groningen"
			};
			int selectedCity = 1; // Rotterdam

			OwlDialog* dlg = new OwlDialog(12, 44, "ComboBox demo");
			OwlComboBox* cityCombo = new OwlComboBox(12, 2, 6, 26);
			cityCombo->setItems(cities);
			cityCombo->setSelectedIndex(selectedCity);

			cityCombo->setOnChange([this](int index, const std::string& text)
			{
				messageBox(
					"Stad gewijzigd",
					"Index " + std::to_string(index) + ": " + text
				);
			});

			dlg->insert(new OwlLabel(2, 2, "~P~laats:", cityCombo));
			dlg->insert(cityCombo);
			dlg->insert(new OwlButton(8, 9, 11, "~O~K", cmOK, true));
			dlg->insert(new OwlButton(23, 9, 12, "~C~ancel", cmCancel));

			int result = execDialog(dlg, &selectedCity);
			if (result == cmOK && selectedCity >= 0 &&
				selectedCity < static_cast<int>(cities.size()))
			{
				messageBox(
					"Gekozen stad",
					"Index " + std::to_string(selectedCity) + ": " + cities[selectedCity]
				);
			}
			event->clear();
			break;
		}

		case cmDosShell:
			openShell();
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

int OwlTest1::openShell()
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

void OwlTest1::showSettingsResult(const SettingsData* settings)
{
	std::string msg = settings->folder +
		" | readOnly=" + (settings->readOnly ? "ja" : "nee") +
		" | sort=" + std::to_string(settings->sortMode);
	messageBox("Instellingen Result", msg);
}

void OwlTest1::cmSettingsOk(OwlDialog* dlg, SettingsData* settings)
{
	if (dlg != nullptr && settings != nullptr)
	{
		dlg->getRecord(settings);
		std::string msg = settings->folder +
			" | readOnly=" + (settings->readOnly ? "ja" : "nee") +
			" | sort=" + std::to_string(settings->sortMode);
		messageBox("Instellingen", msg);
		dlg->endModal(cmOK);
	}
}

void OwlTest1::showGreeting()
{
	messageBox("Invoer", nameInput->getData() + " - " + cityInput->getData());
}

int OwlTest1::openFile(const std::string& defaultFilter)
{
	OpenFileData data;
	data.fileName = "test.txt";
	data.filter = defaultFilter;
	data.selectedCities = { cityInput->getData() };

	OwlDialog* dlg = new OwlDialog(17, 46, "Open bestand");
	OwlInputLine* fileInput = new OwlInputLine(14, 2, 28);
	OwlInputLine* filterInput = new OwlInputLine(14, 4, 28);
	OwlList* cityList = new OwlList(
		14, 6, 28, 5,
		OwlListSelectionMode::Multi,
		OwlListRecordType::Text
	);
	cityList->setItems({
		"Amsterdam",
		"Rotterdam",
		"Utrecht",
		"Den Haag",
		"Eindhoven",
		"Groningen"
		});

	cityList->setOnActivate([fileInput](int index, const std::string& text)
	{
		(void)index;
		fileInput->setRecord(&text);
	});

	dlg->insert(new OwlLabel(2, 2, "~B~estand:", fileInput));
	dlg->insert(fileInput);
	dlg->insert(new OwlLabel(2, 4, "~F~ilter:", filterInput));
	dlg->insert(filterInput);
	dlg->insert(new OwlLabel(2, 6, "~S~tad:", cityList));
	dlg->insert(cityList);
	dlg->insert(new OwlButton(4, 13, 11, "~O~K", true, this, &OwlTest1::cmOk, dlg));

	dlg->insert(new OwlButton(17, 13, 12, "~B~lader", cmBrowse));
	dlg->insert(new OwlButton(31, 13, 12, "~C~ancel", cmCancel));

	int result = execDialog(dlg, &data);
	if (result != cmOK)
	{
		return -1;
	}

	return static_cast<int>(data.selectedCities.size());
}

void OwlTest1::handleOpenFile()
{
	std::string path;
	if (!fileDialog(path, "Open BTree bestand", "*.dat"))
	{
		return;
	}

	OwlBTree bt;
	bt.open(
		path,
		"r+",
		static_cast<uint32_t>(offsetof(KlantRecord, id)),
		static_cast<uint32_t>(sizeof(KlantRecord::id)),
		static_cast<uint32_t>(sizeof(KlantRecord)),
		OwlBTree::KeyType::STR
	);

	if (!bt.isOpen() || bt.getStatus() != btSuccess)
	{
		messageBox("BTree fout", "Openen mislukt, status: " + bt.getStatus(), msgError);
		return;
	}

	std::vector<OwlTable::RowRow> tableRows;
	KlantRecord rec{};

	while (true)
	{
		std::memset(&rec, 0, sizeof(rec));
		bt.readNext(reinterpret_cast<char*>(&rec));
		if (bt.getStatus() != btSuccess)
		{
			break;
		}
		tableRows.push_back({
			fieldToString(rec.id),
			fieldToString(rec.naam),
			fieldToString(rec.stad)
			});
	}

	// Leeg of nieuw bestand: vul met 3 testrecords en laad ze direct in tableRows
	if (tableRows.empty())
	{
		const KlantRecord samples[3] = {
			{ "K001", "Johan", "Rotterdam" },
			{ "K002", "Sanne", "Amsterdam" },
			{ "K003", "Bram", "Utrecht" }
		};

		for (int i = 0; i < 3; ++i)
		{
			bt.write(reinterpret_cast<const char*>(&samples[i]));
			tableRows.push_back({
				fieldToString(samples[i].id),
				fieldToString(samples[i].naam),
				fieldToString(samples[i].stad)
				});
		}
	}

	bt.close();

	int selectedRow = 0;
	OwlDialog* dlg = new OwlDialog(14, 56, "BTree records");
	OwlTable* table = new OwlTable(2, 2, 50, 8);
	table->setColumns({
	{ "ID", 8 },
	{ "Naam", 20 },
	{ "Stad", 20 }
		});
	table->setRows(tableRows);
	table->setOnActivate([this](int row, int col, const std::string& cell)
	{
		messageBox(
			"Cel gekozen",
			"Rij " + std::to_string(row) + ", kolom " + std::to_string(col) + ": " + cell
		);
	});
	dlg->insert(table);
	dlg->insert(new OwlButton(14, 11, 11, "~O~K", cmOK, true));
	dlg->insert(new OwlButton(29, 11, 12, "~C~ancel", cmCancel));
	execDialog(dlg, &selectedRow);
}
void OwlTest1::newFile(std::string msg)
{
	messageBox("Nieuw", msg);
}

void OwlTest1::cmOk(OwlDialog* dlg)
{
	if (dlg != nullptr && dlg->valid(cmOK))
	{
		dlg->endModal(cmOK);
	}
}

OwlStatusLine* OwlTest1::initStatusLine()
{
	OwlDesktop* dt = getDesktop();
	return new OwlStatusLine(dt->desktopHeight() - 1, dt->desktopWidth(), {
	OwlStatusItem("~F1~ Help", kbF1, cmAbout),
	OwlStatusItem("~F3~ Open", kbF3, this, &OwlTest1::handleOpenFile),
	OwlStatusItem("~F6~ Next", KEY_F(6), getDesktop(), &OwlDesktop::selectNext),
	OwlStatusItem("~F10~ Menu", kbF10, 0),
	OwlStatusItem("~Alt+X~ Exit", 'x', cmExit)
		});
}

OwlMenubar* OwlTest1::initMenubar()
{
	OwlSubMenu& sub1 =
		*new OwlSubMenu("~F~ile", cmFile) +
		*new OwlMenuItem("~N~ew", this, &OwlTest1::newFile, std::string("Nieuw bestand aangemaakt")) +
		*new OwlMenuItem("~O~pen...", this, &OwlTest1::handleOpenFile) +
		*new OwlMenuItem("~C~hange dir...", cmChangeDir) +
		newLine() +
		*new OwlMenuItem("DOS ~s~hell", cmDosShell) +
		*new OwlMenuItem("Calendar", cmCalendar) +
		newLine() +
		*new OwlMenuItem("E~x~it", cmExit);
	OwlSubMenu& sub2 =
		*new OwlSubMenu("~E~dit", cmEdit) +
		*new OwlMenuItem("~C~opy...", cmCopy) +
		*new OwlMenuItem("~D~elete...", cmDelete) +
		newLine() +
		*new OwlMenuItem("~T~abel...", cmTableDemo) +
		*new OwlMenuItem("C~o~mboBox...", cmComboDemo);
	OwlSubMenu& sub3 =
		*new OwlSubMenu("~H~elp", cmHelp) +
		*new OwlMenuItem("~A~bout...", cmAbout);
	OwlMenubar* menuBar = new OwlMenubar(sub1 + sub2 + sub3);
	return menuBar;
}

void OwlTest1::init()
{
	OwlDesktop* deskTop = OwlApplication::getInstance()->getDesktop();
	OwlFrameWindow* mainWindow = new OwlFrameWindow(25, 3, 10, 40, "Main");
	nameInput->setGrowMode(gfGrowHiX);
	mainWindow->insert(new OwlLabel(2, 2, "~N~aam:", nameInput));
	mainWindow->insert(nameInput);
	cityInput->setGrowMode(gfGrowHiX);
	mainWindow->insert(new OwlLabel(2, 4, "~S~tad:", cityInput));
	mainWindow->insert(cityInput);
	mainWindow->insert(new OwlButton(12, 6, 12, "~T~oon", this, &OwlTest1::showGreeting));
	deskTop->insert(mainWindow);
	OwlFrameWindow* editorWin = new OwlFrameWindow(2, 2, 10, 40, "Editor");
	OwlEditor* editor = new OwlEditor(1, 1, 8, 38);
	editor->setGrowMode(gfGrowHiX | gfGrowHiY);
	editor->loadFromFile("README.md");
	editorWin->insert(editor);
	deskTop->insert(editorWin);
	deskTop->setFocus(mainWindow);
}

int OwlTestApp1()
{
	OwlConfig cfg("owl.properties");
	OwlEnvironment env;
	env.logfile = cfg.getProperty("logfile");
	env.loglevel = OwlDebug;
	OwlTest1 app(&env);
	app.init();
	app.run();
	return 0;
}
