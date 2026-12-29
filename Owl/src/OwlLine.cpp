//--------------------------------------------------------------------
// File       : OwlLine.cpp
//
// Purpose    : Implementation for the OwlLine class
//
// Author     : Johan den Boer
//--------------------------------------------------------------------

#define Uses_OwlLine
#define Uses_OwlWindow
#define Uses_OwlDisplay

#include <Owl.h>

using namespace owl;

//--------------------------------------------------------------------
OwlLine::OwlLine(int x, int y, int w, attr_t lineChar)
    : OwlWindow(x, y, 1, w, ""), lineChar(lineChar)
{
    setState(sfVisible, true);
    setState(sfSelectable, false);
    setGrowMode(gfGrowHiX);
}

//--------------------------------------------------------------------
OwlLine::OwlLine(OwlDimension dim, attr_t lineChar)
    : OwlWindow(), lineChar(lineChar)
{
    dim.setHeigth(1); // Let op de spelling 'setHeigth' in jouw OwlDimension klasse!
    setDimensions(dim);
    setState(sfVisible, true);
    setState(sfSelectable, false);
    setGrowMode(gfGrowHiX);
}

//--------------------------------------------------------------------
//--------------------------------------------------------------------
void OwlLine::paint()
{
    if (!getState(sfVisible))
    {
        return;
    }

    OwlRect bounds = getClippedBounds();
    if (bounds.isEmpty())
    {
        return;
    }

    // Haal de kleur op uit de palette-hiërarchie (erft nu cBlack van ArticleView)
    attr_t drawColor = mapColor(palBackground);

    OwlDisplay display;
    int len = bounds.width;
    if (len > maxDataBuffer)
    {
        len = maxDataBuffer;
    }

    display.moveChar(lineChar, 0, len, drawColor);
    display.writeLine(bounds.screenY, bounds.screenX, len, 1);
}

//--------------------------------------------------------------------
void OwlLine::setLineChar(attr_t ch)
{
    lineChar = ch;
}

//--------------------------------------------------------------------
attr_t OwlLine::getLineChar() const
{
    return lineChar;
}
