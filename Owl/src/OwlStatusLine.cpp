//-----------------------------------------------------------------------------------
// Program    : OwlStatusLine.cpp
//
// Doel       : Implementation for OwlStatusLine class
//
// Author     : Johan den Boer
//-----------------------------------------------------------------------------------

#define Uses_OwlStatusLine
#define Uses_OwlWindow
#define Uses_OwlDisplay
#define Uses_OwlEvent
#define Uses_OwlKey

#include <Owl.h>
#include <cctype>

using namespace owl;

namespace
{
    void triggerStatusItem(const OwlStatusItem& item, OwlEvent* event)
    {
        if (item.hasAction())
        {
            event->clear();
            item.executeAction();
        } else if (item.getCommand() != 0)
        {
            event->eventType = commandEvent;
            event->command = item.getCommand();
            event->key = 0;
        } else if (item.getKey() != 0)
        {
            event->eventType = keyEvent;
            event->key = item.getKey();
            event->command = 0;
        }
    }
}

//-----------------------------------------------------------------------------------
OwlStatusItem::OwlStatusItem(const std::string& label, int key, int command)
    : label(label), key(key), command(command), action(nullptr)
{
}

//-----------------------------------------------------------------------------------
OwlStatusItem::OwlStatusItem(const std::string& label, int key, ActionCallback action)
    : label(label), key(key), command(0), action(action)
{
}

//-----------------------------------------------------------------------------------
const std::string& OwlStatusItem::getLabel() const
{
    return label;
}

//-----------------------------------------------------------------------------------
int OwlStatusItem::getKey() const
{
    return key;
}

//-----------------------------------------------------------------------------------
int OwlStatusItem::getCommand() const
{
    return command;
}

//-----------------------------------------------------------------------------------
bool OwlStatusItem::hasAction() const
{
    return action != nullptr;
}

//-----------------------------------------------------------------------------------
void OwlStatusItem::executeAction() const
{
    if (action != nullptr)
    {
        action();
    }
}

//-----------------------------------------------------------------------------------
OwlStatusLine::OwlStatusLine(int y, int width, const std::vector<OwlStatusItem>& items)
    : OwlWindow(0, y, 1, width, ""), items(items)
{
    setState(sfSelectable, false);
    setState(sfTopLevel, false);
    setColor(cMenu);
}

//-----------------------------------------------------------------------------------
OwlStatusLine::~OwlStatusLine()
{
}

//-----------------------------------------------------------------------------------
void OwlStatusLine::setItems(const std::vector<OwlStatusItem>& newItems)
{
    items = newItems;
}

//-----------------------------------------------------------------------------------
void OwlStatusLine::addItem(const OwlStatusItem& item)
{
    items.push_back(item);
}

//-----------------------------------------------------------------------------------
void OwlStatusLine::setStatusText(const std::string& text)
{
    statusText = text;
}

//-----------------------------------------------------------------------------------
void OwlStatusLine::paint()
{
    OwlDisplay b;
    OwlDimension dim = getDimensions();
    int w = dim.getWidth();
    if (w <= 0)
    {
        return;
    }

    attr_t normalAttr = getColor();
    attr_t hotAttr = cSelhotMenu;

    b.moveChar(kbSpace, 0, w, normalAttr);

    int col = 1;
    for (size_t idx = 0; idx < items.size() && col < w; ++idx)
    {
        if (idx > 0)
        {
            if (col + 2 < w)
            {
                b.moveChar(kbSpace, col++, 1, normalAttr);
                b.moveChar(owlSingleVL, col++, 1, normalAttr);
                b.moveChar(kbSpace, col++, 1, normalAttr);
            }
            else
            {
                break;
            }
        }

        const std::string& label = items[idx].getLabel();
        for (size_t i = 0; i < label.length() && col < w; ++i)
        {
            if (label[i] != kbTilde)
            {
                b.moveChar(label[i], col++, 1, normalAttr);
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
    }

    // Optionele melding rechts uitgelijnd op de statusbalk
    if (!statusText.empty() && col + 2 < w)
    {
        int avail = w - col - 2;
        std::string clipped = statusText.substr(0, static_cast<size_t>(avail));
        int rightStart = w - 1 - static_cast<int>(clipped.length());
        b.moveStr(clipped, rightStart, normalAttr);
    }

    b.writeLine(dim.getY(), dim.getX(), w, 1);
}

//-----------------------------------------------------------------------------------
void OwlStatusLine::handleEvent(OwlEvent* event)
{
    if (event->eventType == mouseEvent)
    {
        OwlDimension dim = getDimensions();
        int w = dim.getWidth();
        if (event->mouseY == dim.getY() && w > 0)
        {
            int col = dim.getX() + 1;
            for (size_t idx = 0; idx < items.size() && col < dim.getX() + w; ++idx)
            {
                if (idx > 0)
                {
                    if (col + 2 < dim.getX() + w)
                    {
                        col += 3; // " │ "
                    } else
                    {
                        break;
                    }
                }

                int startCol = col;
                const std::string& label = items[idx].getLabel();
                for (size_t i = 0; i < label.length() && col < dim.getX() + w; ++i)
                {
                    if (label[i] != kbTilde)
                    {
                        ++col;
                    } else if (i + 1 < label.length())
                    {
                        ++i;
                        ++col;
                        if (i + 1 < label.length() && label[i + 1] == kbTilde)
                        {
                            ++i;
                        }
                    }
                }

                if (event->mouseX >= startCol && event->mouseX < col)
                {
                    triggerStatusItem(items[idx], event);
                    return;
                }
            }
        }
        return;
    }

    if (event->eventType == keyEvent)
    {
        OWL_DEBUG("key=" + std::to_string(event->key) + " KEY_F(3)=" + std::to_string(KEY_F(3)));
    }
    if (event->eventType != keyEvent)
    {
        return;
    }

    for (const OwlStatusItem& item : items)
    {
        int itemKey = item.getKey();
        bool matched = (itemKey != 0 && event->key == itemKey);

        if (!matched && itemKey >= 32 && itemKey <= 126)
        {
            char altChar = altKeyToChar(event->key);
            if (altChar != 0 && altChar == static_cast<char>(std::tolower(static_cast<unsigned char>(itemKey))))
            {
                matched = true;
            }
        }

        if (matched)
        {
            triggerStatusItem(item, event);
            return;
        }
    }
}