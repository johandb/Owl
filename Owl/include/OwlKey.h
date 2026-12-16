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
#define kbReturn    '\r'            // Return key
#define kbEnter		'\n'			// Enter or send
#define kbKeyEnter  KEY_ENTER       // Enter
#define kbSpace     ' '             // Space
#define kbTilde		'~'				// Tilde

#define kbNextPage	KEY_NPAGE		// next page
#define kbPrevPage	KEY_PPAGE		// previous page
#define kbDown		KEY_DOWN		// Down arrow key
#define kbUp		KEY_UP			// Up arrow key
#define kbLeft		KEY_LEFT		// Left arrow key
#define kbRight		KEY_RIGHT		// Right arrow key
#define kbHome		KEY_HOME		// home key
#define kbBackspace	KEY_BACKSPACE   // not on pc
#define kbEnd		KEY_END         // end key

#define kbBS        '\b'            // Backspace
#define kbErase     KEY_BACKSPACE   // Erase key
#define kbRubout    '^?'            // Rubout key
#define kbInsert    KEY_IC          // Insert key
#define kbDelete    KEY_DC          // Delete key


#endif

