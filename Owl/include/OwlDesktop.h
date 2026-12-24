//--------------------------------------------------------------------
// File	      : OwlDesktop.h
//
// Purpose    : Interface for the OwlDesktop class
//
// Author     : Johan den Boer
//
// Created on : 20 mei 2009, 20:27
//--------------------------------------------------------------------

//-----------------------------------------------------------------------------------
#if defined(Uses_OwlDesktop) && !defined( __OwlDesktop)
#define __OwlDesktop


//--------------------------------------------------------------------
namespace owl
{

class OwlMenubar;
class OwlStatusLine;
class OwlBackground;

//----------------------------------------------------------------
class OwlDesktop
{
public:
    OwlDesktop();
    ~OwlDesktop();

    int desktopHeight() const;
    int desktopWidth() const;

	void insert(OwlWindow* child);
	void show();
    void selectNext();

    void setMenubar(OwlMenubar* menuBar);
    void setFocus(OwlWindow* win);

    void handleEvent(OwlEvent* event);
    int execView(OwlWindow* view, bool autoDelete = true);
    bool isDragging() const { return draggingWindow != nullptr; }
    bool isResizing() const { return resizingWindow != nullptr; }

    void setStatusLine(OwlStatusLine* sl);

    void setDefaultPalette(const OwlColorPalette& pal);
    const OwlColorPalette& getDefaultPalette() const;

private:
    OwlWindow* draggingWindow = nullptr;
    void initialize();

    int lines;
    int cols;

    int dragOffsetX = 0;
    int dragOffsetY = 0;
    OwlWindow* resizingWindow = nullptr;
    bool ignoreNextMenuMouseUp = false;

    OwlWindow* desktop;
    OwlMenubar* menuBar;
    OwlStatusLine* statusLine;
    OwlBackground* background;
};

}

#endif

