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
OwlBackground::OwlBackground(OwlDimension dim, attr_t ch)
	: OwlWindow(dim.getX(), dim.getY(), dim.getHeight(), dim.getWidth())
{
	bg = ch;
	setState(sfSelectable, false);
}

//-----------------------------------------------------------------------------------
void OwlBackground::paint()
{
	OwlDisplay b;
	OwlDimension dimension = getDimensions();

	b.moveChar(bg, 0, dimension.getWidth(), getColor());
	b.writeLine(dimension.getY(), dimension.getX(), dimension.getWidth(), dimension.getHeight());
}

