//-----------------------------------------------------------------------------------
// Program    : OwlBackground.cpp
//
// Doel       : Implementation for OwlBackground class
//
// Author     : Johan den Boer
//
// Created on : 20 mei 2009, 20:27
//-----------------------------------------------------------------------------------

//-----------------------------------------------------------------------------------
#define Uses_OwlBackground
#define Uses_OwlDimension
#define Uses_OwlWindow

#include <Owl.h>

using namespace owl;

//-----------------------------------------------------------------------------------
namespace
{
	wchar_t toWideBg(attr_t ch)
	{
		if (ch == ACS_CKBOARD || ch == 0xB1) return 0x2592; // ▒
		if (ch == 0xB0) return 0x2591;                      // ░
		if (ch == 0xB2) return 0x2593;                      // ▓
		return static_cast<wchar_t>(ch & A_CHARTEXT);
	}
}

//-----------------------------------------------------------------------------------
OwlBackground::OwlBackground(OwlDimension dim, wchar_t ch)
	: OwlWindow(dim.getX(), dim.getY(), dim.getHeight(), dim.getWidth())
{
	bg = ch;
	setState(sfSelectable, false);
}

//-----------------------------------------------------------------------------------
OwlBackground::OwlBackground(OwlDimension dim, attr_t ch)
	: OwlWindow(dim.getX(), dim.getY(), dim.getHeight(), dim.getWidth())
{
	bg = toWideBg(ch);
	setState(sfSelectable, false);
}

//-----------------------------------------------------------------------------------
void OwlBackground::paint()
{
	OwlDisplay b;
	OwlDimension dimension = getDimensions();

	b.moveChar(static_cast<attr_t>(bg), 0, dimension.getWidth(), getColor());
	b.writeLine(dimension.getY(), dimension.getX(), dimension.getWidth(), dimension.getHeight());
}

