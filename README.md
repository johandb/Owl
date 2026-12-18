# Owl TUI Framework

**Owl** is a C++ text-based user interface (TUI) framework built on top of curses (`ncurses` / `PDCurses`) and inspired by **Turbo Vision**. It provides an application loop, desktop management, windows, modal dialogs, menus, a status line, widgets, event routing with callback support, and hierarchical color palettes.

## Author

Johan den Boer

## Key Features

- **Turbo Vision-inspired architecture**: Uses selective header inclusion macros (`Uses_OwlApplication`, `Uses_OwlDesktop`, `Uses_OwlDialog`, `Uses_OwlStatusLine`, and more) before `#include <Owl.h>`.
- **Application & desktop lifecycle**: `OwlApplication` manages initialization, configuration (`OwlConfig`), logging (`OwlLogger` / `OWL_DEBUG`), display setup (`OwlDisplay`), and the main event loop. `OwlDesktop` coordinates windows, background (`OwlBackground`), menu bar (`OwlMenubar`), status line (`OwlStatusLine`), and modal views (`execView`).
- **Event routing & actions**: Supports keyboard and command events (`keyEvent`, `commandEvent`, `noEvent`), optional event queue posting (`putEvent`, `putCommand`, `removeEventsForTarget`) with target routing, and direct C++ callbacks (lambdas, `std::function<void()>`, and member function pointers with arguments).
- **Menus & status line**:
  - `OwlMenubar`, `OwlSubMenu`, and `OwlMenuItem` with `~` hotkey markers and command or member-function bindings.
  - `OwlStatusLine` and `OwlStatusItem` supporting key shortcuts (including function keys and `Alt` combinations via `kbAlt` / `altKeyToChar`), command IDs, direct callbacks, and right-aligned status text via `setStatusText`.
- **Windows, dialogs & widgets**:
  - `OwlWindow`, `OwlFrameWindow`, `OwlDialog`
  - `OwlLabel`, `OwlButton`, `OwlInputLine`, `OwlCheckBox`, `OwlRadioButtonGroup`
  - `OwlList` (single/multi-selection, `setOnActivate`)
  - `OwlTable` (scrollable columns and rows, `setOnActivate`)
  - `OwlMessageBox` and `owl::messageBox(...)` helper with modes `msgInfo`, `msgWarning`, and `msgError`
- **Hierarchical color palettes**: `OwlColorPalette` maps logical roles (`palBackground`, `palBorder`, `palText`, `palTitle`, `palHotText`) to curses attributes (`attr_t`). Child views inherit colors up the `parent` chain via `OwlWindow::mapColor`, falling back to the default palette configured on `OwlDesktop`.

## Architecture Overview

| Component | Responsibility |
| --- | --- |
| `OwlApplication` | Initializes display/logging/desktop, runs the main loop, dispatches events, and runs dialogs (`execDialog`). |
| `OwlDesktop` | Owns the root desktop window, background, menu bar, status line, default color palette, and modal loop (`execView`). |
| `OwlDisplay` | Wraps curses initialization, color pairs (`init_pair`), keyboard input (`getKey`), line buffers, and screen refresh. |
| `OwlWindow` / `OwlFrameWindow` | Base view hierarchy (`parent`, `childList`), focus/selection state, framed borders, centered titles, and palette lookup. |
| `OwlMenubar` / `OwlStatusLine` | Top menu bar and bottom shortcut bar with `~`-highlighted hotkeys. |
| `OwlMessageBox` | Centered modal message dialog styled per `OwlMessageMode` (`msgInfo`, `msgWarning`, `msgError`). |
| `OwlColorPalette` | Role-based color mapping with parent-chain fallback. |

## Quick Start

Define the `Uses_*` macros for the components you need before including `<Owl.h>`:

```cpp
#define Uses_OwlConfig
#define Uses_OwlLogger
#define Uses_OwlApplication
#define Uses_OwlEnvironment
#define Uses_OwlFrameWindow
#define Uses_OwlMenubar
#define Uses_OwlStatusLine
#define Uses_OwlMessageBox
#define Uses_OwlLabel
#define Uses_OwlInputLine
#define Uses_OwlButton
#define Uses_OwlEvent

#include <Owl.h>

using namespace owl;

const int cmFile  = 1;
const int cmAbout = 2;
const int cmExit  = 3;

class MyApp : public OwlApplication
{
public:
    MyApp(OwlEnvironment* env) : OwlApplication(env) {}

    OwlMenubar* initMenubar() override
    {
        OwlSubMenu& fileMenu =
            *new OwlSubMenu("~F~ile", cmFile) +
            *new OwlMenuItem("~A~bout...", cmAbout) +
            newLine() +
            *new OwlMenuItem("E~x~it", cmExit);

        return new OwlMenubar(fileMenu);
    }

    OwlStatusLine* initStatusLine() override
    {
        OwlDesktop* dt = getDesktop();
        return new OwlStatusLine(dt->desktopHeight() - 1, dt->desktopWidth(), {
            OwlStatusItem("~F1~ Help", KEY_F(1), cmAbout),
            OwlStatusItem("~F3~ Open", KEY_F(3), this, &MyApp::onOpen),
            OwlStatusItem("~Alt+X~ Exit", 'x', cmExit)
        });
    }

    void onOpen()
    {
        messageBox("Info", "Open action triggered", msgInfo);
    }

    void handleEvent(OwlEvent* event) override
    {
        OwlApplication::handleEvent(event);

        if (event->eventType == commandEvent)
        {
            switch (event->command)
            {
            case cmAbout:
                messageBox("About Owl", "Owl TUI Framework v1.0", msgInfo);
                event->clear();
                break;
            case cmExit:
                running = false;
                event->clear();
                break;
            }
        }
    }

    void init()
    {
        OwlDesktop* dt = getDesktop();
        OwlFrameWindow* win = new OwlFrameWindow(3, 3, 10, 40, "Main");
        dt->insert(win);
    }
};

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
```

## Message Box Modes & Color Palettes

`owl::messageBox(title, message, mode)` defaults to `msgInfo` and supports three modes:

| Mode | Background | Border & Title | Message Text |
| --- | --- | --- | --- |
| `msgInfo` | Cyan | Yellow on cyan (`A_BOLD`) | White on cyan (`A_BOLD`) |
| `msgWarning` | Yellow | Black on yellow | Black on yellow |
| `msgError` | Red | White on red (`A_BOLD`) | White on red (`A_BOLD`) |

Standard windows (`OwlFrameWindow`) inherit the default palette on `OwlDesktop` (blue background with white border and title via `COLOR_PAIR(4)`), which can be overridden globally with `deskTop->setDefaultPalette(...)` or per window with `window->setPalette(...)`.

## Building

Compile your application and the Owl source files with a C++11 (or newer) compiler and link against `ncurses` (on Linux/macOS) or `PDCurses` (on Windows, defining `PDCURSES` so Alt-key translation uses `ALT_A`..`ALT_Z`).

```bash
g++ -std=c++17 -I/path/to/owl/include OwlTest.cpp /path/to/owl/src/*.cpp -lncurses -o owl_test
```
