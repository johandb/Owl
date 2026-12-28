//-----------------------------------------------------------------------------------
// Program    : OwlCheckBox.cpp
//
// Doel       : Implementation for OwlCheckBox class
//
// Author     : Johan den Boer
//-----------------------------------------------------------------------------------

#define Uses_OwlCheckBox
#define Uses_OwlWindow
#define Uses_OwlDisplay
#define Uses_OwlEvent
#define Uses_OwlKey
#define Uses_OwlColorPalette

#include <Owl.h>
#include <cctype>

using namespace owl;

//-----------------------------------------------------------------------------------
OwlCheckBox::OwlCheckBox(int x, int y, const std::string& label, bool initialState)
    : OwlWindow(x, y, 1, static_cast<int>(label.length()) + 4, ""),
    label(label),
    checked(initialState)
{
    setState(sfSelectable, true);
    setState(sfTopLevel, false);
    setColor(cField);
}

//-----------------------------------------------------------------------------------
OwlCheckBox::~OwlCheckBox()
{
}

//-----------------------------------------------------------------------------------
bool OwlCheckBox::isChecked() const
{
    return checked;
}

//-----------------------------------------------------------------------------------
void OwlCheckBox::setChecked(bool state)
{
    checked = state;
}

//-----------------------------------------------------------------------------------
void OwlCheckBox::toggle()
{
    checked = !checked;
}

//-----------------------------------------------------------------------------------
char OwlCheckBox::getHotKey() const
{
    size_t pos = label.find(kbTilde);
    if (pos != std::string::npos && pos + 1 < label.length())
    {
        return static_cast<char>(std::tolower(static_cast<unsigned char>(label[pos + 1])));
    }
    return 0;
}

//-----------------------------------------------------------------------------------
void OwlCheckBox::paint()
{
    OwlDisplay b;
    OwlDimension dim = getDimensions();
    int w = dim.getWidth();

    int screenX = dim.getX();
    int screenY = dim.getY();
    if (parent != nullptr)
    {
        OwlDimension pDim = parent->getDimensions();
        screenX += pDim.getX();
        screenY += pDim.getY();
    }

    bool isFocused = getState(sfSelected);
    attr_t rowAttr = isFocused
        ? mapColor(palFieldSelected, cItemsel)
        : mapColor(palField, getColor());
    attr_t hotAttr = isFocused
        ? mapColor(palHotTextSelected, cItemhot)
        : mapColor(palButtonHotText, cSelhotMenu);

    b.moveChar(kbSpace, 0, w, rowAttr);
    b.moveStr(checked ? "[x] " : "[ ] ", 0, rowAttr);

    int col = 4;
    for (size_t i = 0; i < label.length() && col < w; ++i)
    {
        if (label[i] != kbTilde)
        {
            b.moveChar(label[i], col++, 1, rowAttr);
        }
        else if (i + 1 < label.length())
        {
            ++i;
            b.moveChar(label[i], col++, 1, hotAttr);
            if (i + 1 < label.length() && label[i + 1] == kbTilde)
            {
                ++i;
            }
        }
    }

    b.writeLine(screenY, screenX, w, 1);
}

//-----------------------------------------------------------------------------------
void OwlCheckBox::handleEvent(OwlEvent* event)
{
    if (event->eventType == mouseEvent)
    {
        if (containsPoint(event->mouseX, event->mouseY))
        {
            select();
            toggle();
            event->clear();
        }
        return;
    }

    if (event->eventType != keyEvent)
    {
        return;
    }

    char altChar = altKeyToChar(event->key);
    if (altChar != 0)
    {
        char hot = getHotKey();
        if (hot != 0 && altChar == hot)
        {
            select();
            toggle();
            event->clear();
            return;
        }
    }

    if (!getState(sfSelected))
    {
        return;
    }

    if (event->key == kbSpace || event->key == 'x' || event->key == 'X')
    {
        toggle();
        event->clear();
    }
}

//-----------------------------------------------------------------------------------
size_t OwlCheckBox::dataSize() const
{
    return sizeof(bool);
}

//-----------------------------------------------------------------------------------
size_t OwlCheckBox::dataAlign() const
{
    return alignof(bool);
}

//-----------------------------------------------------------------------------------
void OwlCheckBox::getRecord(void* rec)
{
    if (rec != nullptr)
    {
        *static_cast<bool*>(rec) = checked;
    }
}

//-----------------------------------------------------------------------------------
void OwlCheckBox::setRecord(const void* rec)
{
    if (rec != nullptr)
    {
        checked = *static_cast<const bool*>(rec);
    }
}
