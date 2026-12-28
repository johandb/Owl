//--------------------------------------------------------------------
// File	      : OwlKey.h
//
// Purpose    : Owl key defenitions
//
// Author     : Johan den Boer
//
// Created on : 20 mei 2009, 20:27
//--------------------------------------------------------------------


//--------------------------------------------------------------------
#if defined(Uses_OwlKey) && !defined( __OwlKey)
#define __OwlKey

//--------------------------------------------------------------------
#define kbEsc		0x1b			// key escape
#define kbTab		0x09			// key tab
#define kbShiftTab  KEY_BTAB        // key btab
#define kbReturn    '\r'            // Return key
#define kbEnter		'\n'			// Enter or send
#define kbKeyEnter  KEY_ENTER       // Enter
#define kbSpace     ' '             // Space
#define kbTilde		'~'				// Tilde
#define kbMark      'X'             // Mark

#define kbNextPage	KEY_NPAGE		// next page
#define kbPrevPage	KEY_PPAGE		// previous page
#define kbDown		KEY_DOWN		// Down arrow key
#define kbUp		KEY_UP			// Up arrow key
#define kbLeft		KEY_LEFT		// Left arrow key
#define kbRight		KEY_RIGHT		// Right arrow key
#define kbHome		KEY_HOME		// home key
#define kbBackspace	KEY_BACKSPACE   // not on pc
#define kbEnd		KEY_END         // end key

#define kbF1        KEY_F(1)        // F1
#define kbF2        KEY_F(2)        // F2
#define kbF3        KEY_F(3)        // F3
#define kbF4        KEY_F(4)        // F4
#define kbF5        KEY_F(5)        // F5
#define kbF6        KEY_F(6)        // F6
#define kbF7        KEY_F(7)        // F7
#define kbF8        KEY_F(8)        // F8
#define kbF9        KEY_F(9)        // F9
#define kbF10       KEY_F(10)       // F10
#define kbF11       KEY_F(11)       // F11
#define kbF12       KEY_F(12)       // F12

#define kbBS        '\b'            // Backspace
#define kbErase     KEY_BACKSPACE   // Erase key
#define kbRubout    '^?'            // Rubout key
#define kbInsert    KEY_IC          // Insert key
#define kbDelete    KEY_DC          // Delete key

const int kbAltBase = 0x1000;
const int cmOK      = 10;
const int cmCancel  = 11;
const int cmClose   = 100; 

inline int kbAlt(char ch)
{
    return kbAltBase + static_cast<unsigned char>(tolower(static_cast<unsigned char>(ch)));
}

inline char altKeyToChar(int key)
{
    if (key >= kbAltBase + 'a' && key <= kbAltBase + 'z')
    {
        return static_cast<char>(key - kbAltBase);
    }
    return 0;
}

#endif

