//-----------------------------------------------------------------------------------
// Program   : OwlFrameWindow.h
//
// Doel      : Interface for the OwlFrameWindow class
//
// Author    : Johan den Boer
//
// Created on : 20 mei 2009, 20:27
//-----------------------------------------------------------------------------------

#if defined(Uses_OwlFrameWindow) && !defined( __OwlFrameWindow)
#define __OwlFrameWindow

//-----------------------------------------------------------------------------------
namespace owl
{

class OwlWindow;

class OwlFrameWindow : public OwlWindow
{
public :
	OwlFrameWindow(int x, int y, int h, int w, std::string title = "");

	virtual void paint();
	virtual void handleEvent(OwlEvent* event);

private:
	bool dragging = false;
	int dragOffsetX = 0;
	int dragOffsetY = 0;
};

}

#endif
