//-----------------------------------------------------------------------------------
// Program    : OwlButton.cpp
//
// Doel       : Implementation for OwlButton class
//
// Author     : Johan den Boer
//-----------------------------------------------------------------------------------

#define Uses_OwlButton
#define Uses_OwlWindow
#define Uses_OwlDisplay
#define Uses_OwlEvent
#define Uses_OwlKey
#define Uses_OwlColorPalette

#include <Owl.h>
#include <cctype>

using namespace owl;

//-----------------------------------------------------------------------------------
OwlButton::OwlButton(int x, int y, int width, const std::string& title, int command, bool isDefault)
    : OwlWindow(x, y, 1, width, title), command(command), defaultBtn(isDefault), action(nullptr)
{
    setState(sfSelectable, true);
    setState(sfTopLevel, false);
    if (isDefault)
    {
        setState(sfDefault, true);
    }
    setColor(cMenu);
}

//-----------------------------------------------------------------------------------
OwlButton::OwlButton(int x, int y, int width, const std::string& title, ActionCallback action, bool isDefault)
    : OwlWindow(x, y, 1, width, title), command(0), defaultBtn(isDefault), action(action)
{
    setState(sfSelectable, true);
    setState(sfTopLevel, false);
    if (isDefault)
    {
        setState(sfDefault, true);
    }
    setColor(cMenu);
}

//-----------------------------------------------------------------------------------
OwlButton::~OwlButton()
{
}

//-----------------------------------------------------------------------------------
int OwlButton::getCommand() const
{
    return command;
}

//-----------------------------------------------------------------------------------
bool OwlButton::isDefaultButton() const
{
    return defaultBtn;
}

//-----------------------------------------------------------------------------------
bool OwlButton::hasAction() const
{
    return action != nullptr;
}

//-----------------------------------------------------------------------------------
void OwlButton::executeAction()
{
    if (action != nullptr)
    {
        action();
    }
}

//-----------------------------------------------------------------------------------
void OwlButton::paint()
{
    OwlRect bounds = getClippedBounds();
    if (bounds.isEmpty())
    {
        return;
    }

    OwlDisplay b;
    OwlDimension dim = getDimensions();
    int w = dim.getWidth();
    if (w < 4)
    {
        return;
    }

    bool isFocused = getState(sfSelected);
    attr_t btnColor = isFocused ? mapColor(palButtonSelected, cItemsel) : mapColor(palButton, getColor());
    attr_t hotColor = isFocused ? mapColor(palHotTextSelected, cItemhot) : mapColor(palButtonHotText, cItemhot);

    std::string rawTitle = getTitle();
    int visibleLen = 0;
    for (size_t i = 0; i < rawTitle.length(); ++i)
    {
        if (rawTitle[i] != kbTilde)
        {
            ++visibleLen;
        }
    }

    b.moveChar(kbSpace, 0, w, btnColor);
    b.moveChar(defaultBtn ? '<' : '[', 0, 1, btnColor);
    b.moveChar(defaultBtn ? '>' : ']', w - 1, 1, btnColor);

    int col = (w - visibleLen) / 2;
    if (col < 1)
    {
        col = 1;
    }

    for (size_t i = 0; i < rawTitle.length() && col < w - 1; ++i)
    {
        if (rawTitle[i] != kbTilde)
        {
            b.moveChar(rawTitle[i], col++, 1, btnColor);
        } else
        {
            ++i;
            if (i < rawTitle.length())
            {
                b.moveChar(rawTitle[i], col++, 1, hotColor);
                if (i + 1 < rawTitle.length() && rawTitle[i + 1] == kbTilde)
                {
                    ++i;
                }
            }
        }
    }

    b.writeLine(bounds.screenY, bounds.screenX, bounds.width, 1);
}

//-----------------------------------------------------------------------------------
//-----------------------------------------------------------------------------------
void OwlButton::handleEvent(OwlEvent* event)
{
    bool trigger = false;

    if (event->eventType == mouseEvent)
    {
        if (containsPoint(event->mouseX, event->mouseY))
        {
            select();
            trigger = true;
        }
    }
    else if (event->eventType == keyEvent)
    {
        if (getState(sfSelected) &&
            (event->key == kbEnter || event->key == kbReturn || event->key == KEY_ENTER || event->key == kbSpace))
        {
            trigger = true;
        }
        else
        {
            char altChar = altKeyToChar(event->key);
            if (altChar != 0)
            {
                std::string rawTitle = getTitle();
                size_t pos = rawTitle.find(kbTilde);
                if (pos != std::string::npos && pos + 1 < rawTitle.length())
                {
                    char hot = static_cast<char>(std::tolower(static_cast<unsigned char>(rawTitle[pos + 1])));
                    if (hot == altChar)
                    {
                        select();
                        trigger = true;
                    }
                }
            }
        }
    }

    if (trigger)
    {
        if (hasAction())
        {
            event->clear();
            executeAction();
        }
        else
        {
            event->eventType = commandEvent;
            event->command = command;
            event->key = 0;
        }
    }
}
