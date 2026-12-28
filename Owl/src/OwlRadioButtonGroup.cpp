//-----------------------------------------------------------------------------------
// Program    : OwlRadioButtonGroup.cpp
//
// Doel       : Implementation for OwlRadioButtonGroup class
//
// Author     : Johan den Boer
//-----------------------------------------------------------------------------------

#define Uses_OwlRadioButtonGroup
#define Uses_OwlWindow
#define Uses_OwlDisplay
#define Uses_OwlEvent
#define Uses_OwlKey
#define Uses_OwlColorPalette

#include <Owl.h>
#include <cctype>

using namespace owl;

namespace
{
    char getOptionHotKey(const std::string& text)
    {
        size_t pos = text.find(kbTilde);
        if (pos != std::string::npos && pos + 1 < text.length())
        {
            return static_cast<char>(std::tolower(static_cast<unsigned char>(text[pos + 1])));
        }
        return 0;
    }
}

//-----------------------------------------------------------------------------------
OwlRadioButtonGroup::OwlRadioButtonGroup(int x, int y, int width,
    const std::vector<std::string>& options,
    int initialIndex)
    : OwlWindow(x, y, options.empty() ? 1 : static_cast<int>(options.size()), width, ""),
    options(options),
    selectedIndex(0)
{
    setState(sfSelectable, true);
    setState(sfTopLevel, false);
    setColor(cField);
    setSelectedIndex(initialIndex);
}

//-----------------------------------------------------------------------------------
OwlRadioButtonGroup::~OwlRadioButtonGroup()
{
}

//-----------------------------------------------------------------------------------
int OwlRadioButtonGroup::getSelectedIndex() const
{
    if (options.empty())
    {
        return -1;
    }
    return selectedIndex;
}

//-----------------------------------------------------------------------------------
void OwlRadioButtonGroup::setSelectedIndex(int index)
{
    if (options.empty())
    {
        selectedIndex = 0;
        return;
    }

    if (index < 0)
    {
        selectedIndex = 0;
    }
    else if (index >= static_cast<int>(options.size()))
    {
        selectedIndex = static_cast<int>(options.size()) - 1;
    }
    else
    {
        selectedIndex = index;
    }
}

//-----------------------------------------------------------------------------------
std::string OwlRadioButtonGroup::getSelectedOption() const
{
    if (options.empty() || selectedIndex < 0 || selectedIndex >= static_cast<int>(options.size()))
    {
        return "";
    }
    return options[selectedIndex];
}

//-----------------------------------------------------------------------------------
void OwlRadioButtonGroup::paint()
{
    OwlDisplay b;
    OwlDimension dim = getDimensions();
    int w = dim.getWidth();
    int h = dim.getHeight();

    int screenX = dim.getX();
    int screenY = dim.getY();
    if (parent != nullptr)
    {
        OwlDimension pDim = parent->getDimensions();
        screenX += pDim.getX();
        screenY += pDim.getY();
    }

    bool isFocused = getState(sfSelected);
    attr_t normalAttr = mapColor(palField, getColor());

    for (int row = 0; row < h; ++row)
    {
        bool isSelectedRow = (!options.empty() && row == selectedIndex);
        bool highlightRow = (isFocused && isSelectedRow);
        attr_t rowAttr = highlightRow ? mapColor(palFieldSelected, cItemsel) : normalAttr;
        attr_t hotAttr = highlightRow ? mapColor(palHotTextSelected, cItemhot) : mapColor(palHotText, cSelhotMenu);

        b.moveChar(kbSpace, 0, w, rowAttr);

        if (row < static_cast<int>(options.size()) && w > 0)
        {
            std::string prefix = isSelectedRow ? "(o) " : "( ) ";
            b.moveStr(prefix.substr(0, static_cast<size_t>(w)), 0, rowAttr);

            const std::string& opt = options[row];
            int col = 4;
            for (size_t i = 0; i < opt.length() && col < w; ++i)
            {
                if (opt[i] != kbTilde)
                {
                    b.moveChar(opt[i], col++, 1, rowAttr);
                }
                else if (i + 1 < opt.length())
                {
                    ++i;
                    b.moveChar(opt[i], col++, 1, hotAttr);
                    if (i + 1 < opt.length() && opt[i + 1] == kbTilde)
                    {
                        ++i;
                    }
                }
            }
        }

        b.writeLine(screenY + row, screenX, w, 1);
    }
}

//-----------------------------------------------------------------------------------
void OwlRadioButtonGroup::handleEvent(OwlEvent* event)
{
    if (event->eventType == mouseEvent)
    {
        if (!options.empty() && containsPoint(event->mouseX, event->mouseY))
        {
            int screenY = getDimensions().getY();
            if (parent != nullptr)
            {
                screenY += parent->getDimensions().getY();
            }

            int clickedIndex = event->mouseY - screenY;
            if (clickedIndex >= 0 && clickedIndex < static_cast<int>(options.size()))
            {
                select();
                setSelectedIndex(clickedIndex);
                event->clear();
            }
        }
        return;
    }

    if (event->eventType != keyEvent || options.empty())
    {
        return;
    }

    // Alt+<letter> werkt ook als een andere control in hetzelfde venster focus heeft
    char altChar = altKeyToChar(event->key);
    if (altChar != 0)
    {
        for (size_t i = 0; i < options.size(); ++i)
        {
            char hot = getOptionHotKey(options[i]);
            if (hot != 0 && hot == altChar)
            {
                select();
                setSelectedIndex(static_cast<int>(i));
                event->clear();
                return;
            }
        }
    }

    if (!getState(sfSelected))
    {
        return;
    }

    switch (event->key)
    {
    case kbUp:
        setSelectedIndex(selectedIndex - 1);
        event->clear();
        break;

    case kbDown:
        setSelectedIndex(selectedIndex + 1);
        event->clear();
        break;

    case kbHome:
        setSelectedIndex(0);
        event->clear();
        break;

    case kbEnd:
        setSelectedIndex(static_cast<int>(options.size()) - 1);
        event->clear();
        break;

    case kbSpace:
        event->clear();
        break;

    default:
        break;
    }
}

//-----------------------------------------------------------------------------------
size_t OwlRadioButtonGroup::dataSize() const
{
    return sizeof(int);
}

//-----------------------------------------------------------------------------------
size_t OwlRadioButtonGroup::dataAlign() const
{
    return alignof(int);
}

//-----------------------------------------------------------------------------------
void OwlRadioButtonGroup::getRecord(void* rec)
{
    if (rec != nullptr)
    {
        *static_cast<int*>(rec) = getSelectedIndex();
    }
}

//-----------------------------------------------------------------------------------
void OwlRadioButtonGroup::setRecord(const void* rec)
{
    if (rec != nullptr)
    {
        setSelectedIndex(*static_cast<const int*>(rec));
    }
}
