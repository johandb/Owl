//--------------------------------------------------------------------
// File	      : OwlDisplay.h
//
// Purpose    : Interface for the OwlDisplay class
//
// Author     : Johan den Boer
//
// Created on : 20 mei 2009, 20:27
//--------------------------------------------------------------------

//--------------------------------------------------------------------
#if defined(Uses_OwlDisplay) && !defined( __OwlDisplay)
#define __OwlDisplay

//--------------------------------------------------------------------
#include <curses.h>

//--------------------------------------------------------------------
namespace owl
{
//----------------------------------------------------------------
const int maxDataBuffer = 256;

#define aNormal			A_NORMAL		// Normal attribute
#define aBold			A_BOLD			// Highlight attribute
#define aReverse		A_REVERSE		// Reverse attribute
#define aBlink			A_BLINK			// Blinking attribute			
#define aUnderline		A_UNDERLINE		// Undeline attribute

#define bUL     		ACS_ULCORNER	// Upper left corner
#define bUR     		ACS_URCORNER	// Upper right corner
#define bHL     		ACS_HLINE		// Horizontal Line
#define bVL     		ACS_VLINE		// Vertical Line
#define bLL     		ACS_LLCORNER	// Lower left corner
#define bLR     		ACS_LRCORNER	// Lower right corner
#define bLTEE			ACS_LTEE		// LTee
#define bRTEE			ACS_RTEE		// RTee

#define cBlack			COLOR_BLACK
#define cRed			COLOR_RED
#define cGreen			COLOR_GREEN
#define cYellow			COLOR_YELLOW
#define cBlue			COLOR_BLUE
#define cMagenta		COLOR_MAGENTA
#define cCyan			COLOR_CYAN
#define cWhite			COLOR_WHITE

#define cMessageBox		(COLOR_PAIR(2) | aBold)
#define cWindow			(COLOR_PAIR(3) | aBold)
#define cMenu			COLOR_PAIR(6)
#define cFrameSelect	(COLOR_PAIR(4) | aBold)
#define cItemsel        COLOR_PAIR(1)
#define cField          (COLOR_PAIR(6) | aBold)

#define cSelhot			(COLOR_PAIR(4) | aBold)
#define cSelhotMenu		COLOR_PAIR(7)
#define cItemhot        COLOR_PAIR(5)
#define cSelhotWindow   (COLOR_PAIR(9) | aBold)


#define KEY_HOT			'&'

//----------------------------------------------------------------
struct OwlCell
{
    wchar_t ch = L' ';
    attr_t attrs = A_NORMAL;
    short pair = 0;
};

class OwlDisplay
{
public:

    OwlDisplay() : data{} {}

    static void init();
    static void terminate();
    static attr_t makeColor(short fg, short bg, attr_t extraAttrs = A_NORMAL);

    void show();

    int getKey();
    int getLines() const;
    int getCols() const;

    void moveChar(attr_t ch, int pos, int len, attr_t attr);
    void moveBuf(const char *buf, int pos, int bpos, int len, attr_t attr, attr_t sel);
    void moveStr(const std::string& str, int pos, attr_t attr);

    void writeLine(int y, int x, int len, int count);
    void writeChar(int y, int x, attr_t ch, int len);

    void moveTo(int y, int x);
    attr_t getCharAt(int y, int x);
    void putChar(int y, int x, attr_t ch);

    bool getMouseClick(int& x, int& y);
    bool getMouseEvent(int& x, int& y, int& action);
    bool pollMouseDrag(int& x, int& y, bool& buttonDown);

private:
    OwlCell data[maxDataBuffer];
    static bool initialized;
};

}

#endif

