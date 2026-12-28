//-----------------------------------------------------------------------------------
// Program    : OwlLabel.cpp
//
// Doel       : Implementation for OwlLabel class
//
// Author     : Johan den Boer
//-----------------------------------------------------------------------------------

#define Uses_OwlLabel
#define Uses_OwlWindow
#define Uses_OwlDisplay
#define Uses_OwlColorPalette

#include <Owl.h>

using namespace owl;

//-----------------------------------------------------------------------------------
OwlLabel::OwlLabel(int x, int y, const std::string& text, OwlWindow* link)
    : OwlWindow(x, y, 1, static_cast<int>(text.length()), ""), text(text), link(link)
{
    setState(sfSelectable, false); 
    setState(sfTopLevel, false);
    setColor(cWindow);
}

//-----------------------------------------------------------------------------------
OwlLabel::~OwlLabel()
{
}

//-----------------------------------------------------------------------------------
void OwlLabel::setText(const std::string& newText)
{
    text = newText;
}

//-----------------------------------------------------------------------------------
std::string OwlLabel::getText() const
{
    return text;
}

//-----------------------------------------------------------------------------------
void OwlLabel::handleEvent(OwlEvent* event)
{
    if (event->eventType != keyEvent || link == nullptr)
    {
        return;
    }

    char altChar = altKeyToChar(event->key);
    if (altChar == 0)
    {
        return;
    }

    size_t pos = text.find(kbTilde);
    if (pos != std::string::npos && pos + 1 < text.length())
    {
        char hot = static_cast<char>(tolower(static_cast<unsigned char>(text[pos + 1])));
        if (hot == altChar && link->getState(sfSelectable))
        {
            link->select();
            event->clear();
        }
    }
}

//-----------------------------------------------------------------------------------
void OwlLabel::paint()
{
    OwlRect bounds = getClippedBounds();
    if (bounds.isEmpty())
    {
        return;
    }

    OwlDisplay b;
    attr_t normalColor = mapColor(palText, mapColor(palBackground, cWindow));
    attr_t hotColor = mapColor(palLabelHotText, cSelhotWindow);

    int col = 0;
    for (size_t i = 0; i < text.length(); ++i)
    {
        if (text[i] != kbTilde)
        {
            b.moveChar(text[i], col++, 1, normalColor);
        } else
        {
            ++i; // Sla openingstilde over
            if (i < text.length())
            {
                b.moveChar(text[i], col++, 1, hotColor);
                if (i + 1 < text.length() && text[i + 1] == kbTilde)
                {
                    ++i; // Sla sluittilde over
                }
            }
        }
    }

    int drawW = std::min(col, bounds.width);
    if (drawW > 0)
    {
        b.writeLine(bounds.screenY, bounds.screenX, drawW, 1);
    }
}
