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

    void setMenubar(OwlMenubar* menuBar);

    void handleEvent(OwlEvent* event);
    int execView(OwlWindow* view, bool autoDelete = true);

private:
    void initialize();

private:
    int lines;
    int cols;

    OwlWindow* desktop;
    OwlMenubar* menuBar;
};

}

#endif

