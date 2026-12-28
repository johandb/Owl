//--------------------------------------------------------------------
// File		  : OwlDisplay.cpp
//
// Purpose	  : Implementation for OwlDisplay class
//
// Author	  : Johan den Boer
//
// Created on : 20 mei 2009, 20:27
//--------------------------------------------------------------------

//--------------------------------------------------------------------
#define Uses_OwlDisplay
#define Uses_OwlEvent

#ifdef _WIN32
#define NOMINMAX
#include <windows.h>
#undef MOUSE_MOVED
#endif

#include <Owl.h>
#include <clocale>
#include <map>
#include <utility>

using namespace owl;

bool OwlDisplay::initialized = false;

// Voeg bovenaan OwlDisplay.cpp (onder bool OwlDisplay::initialized = false;) toe:
#ifdef _WIN32
static DWORD savedConsoleMode = 0;
static bool hasSavedConsoleMode = false;
#endif

namespace
{
    OwlCell makeCell(wchar_t ch, attr_t attr)
    {
        OwlCell cell;
        cell.ch = ch;
        cell.attrs = attr & (A_ATTRIBUTES & ~A_COLOR);
        cell.pair = static_cast<short>(PAIR_NUMBER(attr));
        return cell;
    }

    void putWideCell(int y, int x, const OwlCell& cell)
    {
#if defined(PDC_WIDE)
        cchar_t wch = static_cast<cchar_t>(cell.ch)
            | cell.attrs
            | COLOR_PAIR(cell.pair);
        mvadd_wch(y, x, &wch);
#elif defined(OWL_WIDE_CURSES)
        wchar_t wstr[2] = { cell.ch, L'\0' };
        cchar_t wch;
        setcchar(&wch, wstr, cell.attrs, cell.pair, nullptr);
        mvadd_wch(y, x, &wch);
#else
        mvaddch(y, x, static_cast<chtype>(cell.ch) | cell.attrs | COLOR_PAIR(cell.pair));
#endif
    }
}

//--------------------------------------------------------------------
void OwlDisplay::init()
{
    if (!initialized)
    {
        setlocale(LC_ALL, "");
        initscr();
        keypad(stdscr, TRUE);
        raw();
        noecho();

        mousemask(ALL_MOUSE_EVENTS | REPORT_MOUSE_POSITION, nullptr);
        mouseinterval(0);
#ifndef _WIN32
        // Schakel muisbewegingen (ook tijdens ingedrukte knop) en SGR-coördinaten in voor Linux-terminals
        printf("\033[?1003h\033[?1006h");
        fflush(stdout);
#endif
#ifdef PDCURSES
        mouse_on(REPORT_MOUSE_POSITION);
#endif

#ifdef _WIN32
        HANDLE hIn = GetStdHandle(STD_INPUT_HANDLE);
        DWORD mode = 0;
        if (GetConsoleMode(hIn, &mode))
        {
            savedConsoleMode = mode;
            hasSavedConsoleMode = true;
            mode &= ~ENABLE_QUICK_EDIT_MODE;
            mode |= (ENABLE_EXTENDED_FLAGS | ENABLE_MOUSE_INPUT);
            SetConsoleMode(hIn, mode);
        }
#endif

        nodelay(stdscr, FALSE);
        start_color();

        init_pair(1, cBlack, cGreen);
        init_pair(2, cYellow, cCyan);
        init_pair(3, cYellow, cBlue);
        init_pair(4, cWhite, cBlue);
        init_pair(5, cRed, cGreen);
        init_pair(6, cBlack, cWhite);
        init_pair(7, cRed, cWhite);
        init_pair(8, cWhite, cRed);
        init_pair(9, cRed, cBlue);

        init_pair(20, COLOR_CYAN, COLOR_CYAN);      // msgInfo achtergrond
        init_pair(21, COLOR_YELLOW, COLOR_CYAN);    // msgInfo rand (geel op cyaan)
        init_pair(22, COLOR_WHITE, COLOR_CYAN);     // msgInfo tekst (wit op cyaan)

        init_pair(23, COLOR_RED, COLOR_RED);        // msgError achtergrond
        init_pair(24, COLOR_WHITE, COLOR_RED);      // msgError rand en tekst (wit op rood)

        init_pair(25, COLOR_YELLOW, COLOR_YELLOW);  // msgWarning achtergrond
        init_pair(26, COLOR_BLACK, COLOR_YELLOW);   // msgWarning rand en tekst (zwart op geel)

        OWL_DEBUG("OwlDisplay::initialize - completed");

        initialized = true;
    }
}

//--------------------------------------------------------------------
void OwlDisplay::terminate()
{
    if (!initialized)
    {
        return;
    }

#ifdef PDCURSES
    mouse_off(ALL_MOUSE_EVENTS | REPORT_MOUSE_POSITION);
#endif
    mousemask(0, nullptr);

    clear();
    refresh();
    flushinp();

#ifndef _WIN32
    printf("\033[?1003l\033[?1006l");
    fflush(stdout);
#endif

    endwin();

#ifdef _WIN32
    HANDLE hIn = GetStdHandle(STD_INPUT_HANDLE);
    if (hasSavedConsoleMode)
    {
        SetConsoleMode(hIn, savedConsoleMode);
    }
    FlushConsoleInputBuffer(hIn);
#endif

    initialized = false;
}

//--------------------------------------------------------------------
int OwlDisplay::getKey()
{
    int key;

    key = getch();
    return key;
}

//--------------------------------------------------------------------
int OwlDisplay::getLines() const
{
    return LINES;
}

//--------------------------------------------------------------------
int OwlDisplay::getCols() const
{
    return COLS;
}

//--------------------------------------------------------------------
void OwlDisplay::show()
{
    refresh();
}

//--------------------------------------------------------------------
bool OwlDisplay::getMouseClick(int& x, int& y)
{
    MEVENT ev;
#ifdef PDC_WIDE
    // PDCurses zonder NCURSES_MOUSE_VERSION gebruikt nc_getmouse() voor MEVENT
    if (nc_getmouse(&ev) != OK)
    {
        return false;
    }
#else
    if (getmouse(&ev) != OK)
    {
        return false;
    }
#endif
    if (ev.bstate & (BUTTON1_PRESSED | BUTTON1_CLICKED))
    {
        x = ev.x;
        y = ev.y;
        return true;
    }
    return false;
}

//--------------------------------------------------------------------
bool OwlDisplay::getMouseEvent(int& x, int& y, int& action)
{
    MEVENT ev;
#ifdef PDC_WIDE
    if (nc_getmouse(&ev) != OK)
    {
        return false;
    }
#else
    if (getmouse(&ev) != OK)
    {
        return false;
    }
#endif
    x = ev.x;
    y = ev.y;

    OWL_DEBUG("MOUSE: x=" << x << " y=" << y << " bstate=0x" << std::hex << ev.bstate << std::dec);

    mmask_t moveMask = REPORT_MOUSE_POSITION;
#ifdef BUTTON1_MOVED
    moveMask |= BUTTON1_MOVED;
#endif

    if (ev.bstate & moveMask)
    {
        action = mouseMove;
        return true;
    }
    if (ev.bstate & BUTTON1_PRESSED)
    {
        action = mouseDown;
        return true;
    }
    if (ev.bstate & BUTTON1_RELEASED)
    {
        action = mouseUp;
        return true;
    }
    return false;
}

//--------------------------------------------------------------------
void OwlDisplay::moveTo(int y, int x)
{
    move(y, x);
}

//--------------------------------------------------------------------
bool OwlDisplay::pollMouseDrag(int& x, int& y, bool& buttonDown)
{
#ifdef _WIN32
    HANDLE hIn = GetStdHandle(STD_INPUT_HANDLE);
    DWORD numEvents = 0;

    if (!GetNumberOfConsoleInputEvents(hIn, &numEvents) || numEvents == 0)
    {
        // Geen nieuw event in de wachtrij: controleer alleen of knop nog ingedrukt is
        buttonDown = (GetAsyncKeyState(VK_LBUTTON) & 0x8000) != 0;
        return !buttonDown; // Geef alleen true terug als knop is losgelaten (mouseUp)
    }

    INPUT_RECORD record;
    DWORD read = 0;
    if (PeekConsoleInput(hIn, &record, 1, &read) && read > 0)
    {
        if (record.EventType == MOUSE_EVENT)
        {
            // Haal dit muis-event uit de Win32 buffer zodat PDCurses hem niet dubbel ziet
            ReadConsoleInput(hIn, &record, 1, &read);

            x = record.Event.MouseEvent.dwMousePosition.X;
            y = record.Event.MouseEvent.dwMousePosition.Y;
            buttonDown = (record.Event.MouseEvent.dwButtonState & FROM_LEFT_1ST_BUTTON_PRESSED) != 0;
            return true;
        }
    }
    return false;
#else
    (void)x;
    (void)y;
    (void)buttonDown;
    return false;
#endif
}

//--------------------------------------------------------------------
attr_t OwlDisplay::getCharAt(int y, int x)
{
#if defined(PDC_WIDE)
    cchar_t wch = 0;
    mvin_wch(y, x, &wch);
    return static_cast<attr_t>(wch);
#elif defined(OWL_WIDE_CURSES)
    cchar_t wch;
    if (mvin_wch(y, x, &wch) == ERR)
    {
        return 0;
    }
    wchar_t wstr[CCHARW_MAX] = { 0 };
    attr_t attrs = A_NORMAL;
    short pair = 0;
    getcchar(&wch, wstr, &attrs, &pair, nullptr);
    return (static_cast<attr_t>(wstr[0]) & A_CHARTEXT)
        | (attrs & (A_ATTRIBUTES & ~A_COLOR))
        | COLOR_PAIR(pair);
#else
    return mvinch(y, x);
#endif
}

//--------------------------------------------------------------------
void OwlDisplay::putChar(int y, int x, attr_t ch)
{
    wchar_t wc = static_cast<wchar_t>(ch);
    if (wc >= 0x2500 && wc <= 0x257F)
    {
        putWideCell(y, x, makeCell(wc, A_NORMAL));
        return;
    }
    putWideCell(y, x, makeCell(static_cast<wchar_t>(ch & A_CHARTEXT), ch));
}

//--------------------------------------------------------------------
void OwlDisplay::moveChar(attr_t ch, int pos, int len, attr_t attr)
{
    wchar_t wc = (ch == ACS_CKBOARD) ? static_cast<wchar_t>(0x2592) : static_cast<wchar_t>(ch);
    OwlCell cell = makeCell(wc, attr);
    while (len-- && pos < maxDataBuffer)
    {
        data[pos++] = cell;
    }
}

//--------------------------------------------------------------------
void OwlDisplay::moveBuf(const char *buf, int pos, int bpos,
        int len, attr_t attr, attr_t asel)
{
    bool flag = true;

    while (bpos < len && bpos < maxDataBuffer)
    {
        if (buf[pos] == '\0')
        {
            flag = false;
        }
        if (flag)
        {
            if (buf[pos] == KEY_HOT)
            {
                pos++;
                data[bpos] = makeCell(static_cast<unsigned char>(buf[pos]), asel);
            }
            else
            {
                data[bpos] = makeCell(static_cast<unsigned char>(buf[pos]), attr);
            }
        }
        else
        {
            data[bpos] = makeCell(L' ', attr);
        }
        pos++;
        bpos++;
    }
}

//--------------------------------------------------------------------
void OwlDisplay::moveStr(const std::string& str, int pos, attr_t attr)
{
    for (size_t i = 0; i < str.length() && (pos + static_cast<int>(i)) < maxDataBuffer; i++)
    {
        data[pos + i] = makeCell(static_cast<unsigned char>(str[i]), attr);
    }
}

//--------------------------------------------------------------------
void OwlDisplay::writeLine(int y, int x, int len, int count)
{
    for (int i = 0; i < count; i++)
    {
        for (int pos = 0; pos < len && pos < maxDataBuffer; pos++)
        {
            putWideCell(y + i, x + pos, data[pos]);
        }
    }
}

//--------------------------------------------------------------------
void OwlDisplay::writeChar(int y, int x, attr_t ch, int len)
{
    wchar_t wc = static_cast<wchar_t>(ch);
    OwlCell cell = (wc >= 0x2500 && wc <= 0x257F)
        ? makeCell(wc, A_NORMAL)
        : makeCell(static_cast<wchar_t>(ch & A_CHARTEXT), ch);

    while (len--)
    {
        putWideCell(y, x, cell);
    }
}

//--------------------------------------------------------------------
attr_t OwlDisplay::makeColor(short fg, short bg, attr_t extraAttrs)
{
    if (!initialized)
    {
        init();
    }

    static std::map<std::pair<short, short>, short> pairCache;
    static short nextPair = 30; // Start boven de vaste paren (1..9 en 20..26)

    std::pair<short, short> key(fg, bg);
    auto it = pairCache.find(key);
    if (it != pairCache.end())
    {
        return COLOR_PAIR(it->second) | extraAttrs;
    }

    if (nextPair < COLOR_PAIRS)
    {
        short pairId = nextPair++;
        init_pair(pairId, fg, bg);
        pairCache[key] = pairId;
        return COLOR_PAIR(pairId) | extraAttrs;
    }

    return extraAttrs;
}
