//-----------------------------------------------------------------------------------
// Program   : OwlFrameWindow.h
//
// Doel      : Interface for the OwlFrameWindow class
//
// Author    : Johan den Boer
//
// Created on : 20 mei 2009, 20:27
//-----------------------------------------------------------------------------------

//-----------------------------------------------------------------------------------
// Program   : OwlFrameWindow.h
//
// Doel      : Interface for the OwlFrameWindow class
//
// Author    : Johan den Boer
//
// Created on : 20 mei 2009, 20:27
//-----------------------------------------------------------------------------------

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
	public:
		OwlFrameWindow(int x, int y, int h, int w, std::string title = "");

		virtual void paint();
		virtual void handleEvent(OwlEvent* event);

		void setMinSize(int w, int h) { minWidth = w; minHeight = h; }
		int getMinWidth() const { return minWidth; }
		int getMinHeight() const { return minHeight; }

	private:
		bool dragging = false;
		bool keyboardMoving = false;
		bool keyboardResizing = false;
		int dragOffsetX = 0;
		int dragOffsetY = 0;
		int origX = 0;
		int origY = 0;
		int origWidth = 0;
		int origHeight = 0;
		int minWidth = 10;
		int minHeight = 4;
	};

}

#endif
