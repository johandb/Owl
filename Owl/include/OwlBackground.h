//-----------------------------------------------------------------------------------
// Program   : OwlBackground.h
//
// Doel      : Interface for the OwlBackground class
//
// Author    : Johan den Boer
//
// Created on : 16 februari 2016, 20:27
//-----------------------------------------------------------------------------------

//-----------------------------------------------------------------------------------
#if defined(Uses_OwlBackground) && !defined( __OwlBackground)
#define __OwlBackground

//-----------------------------------------------------------------------------------
namespace owl
{
class OwlWindow;

class OwlBackground : public OwlWindow
{
public:
	OwlBackground(OwlDimension dim, wchar_t ch);
	OwlBackground(OwlDimension dim, attr_t ch);

	virtual void paint();

private:
	wchar_t bg;
};

}

#endif

