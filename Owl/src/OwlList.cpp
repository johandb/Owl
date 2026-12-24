//-----------------------------------------------------------------------------------
// Program    : OwlList.cpp
//
// Doel       : Implementation for OwlList class
//
// Author     : Johan den Boer
//-----------------------------------------------------------------------------------

#define Uses_OwlList
#define Uses_OwlWindow
#define Uses_OwlDisplay
#define Uses_OwlEvent
#define Uses_OwlKey

#include <Owl.h>
#include <algorithm>

using namespace owl;

//-----------------------------------------------------------------------------------
OwlList::OwlList(int x, int y, int width, int height,
    OwlListSelectionMode selMode,
    OwlListRecordType recType)
    : OwlWindow(x, y, height, width, ""),
    selectedIndex(0),
    topIndex(0),
    selectionMode(selMode),
    recordType(recType),
    onActivate(nullptr)
{
    setState(sfSelectable, true);
    setState(sfTopLevel, false);
    setColor(cField);
}

//-----------------------------------------------------------------------------------
OwlList::~OwlList()
{
}

//-----------------------------------------------------------------------------------
void OwlList::setItems(const std::vector<std::string>& newItems)
{
    items = newItems;
    marked.assign(items.size(), false);
    selectedIndex = 0;
    topIndex = 0;
}

//-----------------------------------------------------------------------------------
void OwlList::addItem(const std::string& item)
{
    items.push_back(item);
    marked.push_back(false);
}

//-----------------------------------------------------------------------------------
void OwlList::clearItems()
{
    items.clear();
    marked.clear();
    selectedIndex = 0;
    topIndex = 0;
}

//-----------------------------------------------------------------------------------
const std::vector<std::string>& OwlList::getItems() const
{
    return items;
}

//-----------------------------------------------------------------------------------
int OwlList::getSelectedIndex() const
{
    if (items.empty())
    {
        return -1;
    }
    return selectedIndex;
}

//-----------------------------------------------------------------------------------
void OwlList::setSelectedIndex(int index)
{
    if (items.empty())
    {
        selectedIndex = 0;
        topIndex = 0;
        return;
    }

    if (index < 0)
    {
        selectedIndex = 0;
    }
    else if (index >= static_cast<int>(items.size()))
    {
        selectedIndex = static_cast<int>(items.size()) - 1;
    }
    else
    {
        selectedIndex = index;
    }

    ensureVisible();
}

//-----------------------------------------------------------------------------------
std::string OwlList::getSelectedItem() const
{
    if (items.empty() || selectedIndex < 0 || selectedIndex >= static_cast<int>(items.size()))
    {
        return "";
    }
    return items[selectedIndex];
}

//-----------------------------------------------------------------------------------
void OwlList::setSelectedItem(const std::string& text)
{
    for (size_t i = 0; i < items.size(); ++i)
    {
        if (items[i] == text)
        {
            setSelectedIndex(static_cast<int>(i));
            return;
        }
    }
}

//-----------------------------------------------------------------------------------
void OwlList::setSelectionMode(OwlListSelectionMode mode)
{
    selectionMode = mode;
    if (selectionMode == OwlListSelectionMode::Single)
    {
        clearMarkedItems();
    }
}

//-----------------------------------------------------------------------------------
OwlListSelectionMode OwlList::getSelectionMode() const
{
    return selectionMode;
}

//-----------------------------------------------------------------------------------
bool OwlList::isItemMarked(int index) const
{
    if (index < 0 || index >= static_cast<int>(marked.size()))
    {
        return false;
    }
    return marked[index];
}

//-----------------------------------------------------------------------------------
void OwlList::toggleItemMarked(int index)
{
    if (selectionMode != OwlListSelectionMode::Multi)
    {
        return;
    }
    if (index >= 0 && index < static_cast<int>(marked.size()))
    {
        marked[index] = !marked[index];
    }
}

//-----------------------------------------------------------------------------------
void OwlList::clearMarkedItems()
{
    std::fill(marked.begin(), marked.end(), false);
}

//-----------------------------------------------------------------------------------
std::vector<int> OwlList::getMarkedIndices() const
{
    std::vector<int> result;
    for (size_t i = 0; i < marked.size(); ++i)
    {
        if (marked[i])
        {
            result.push_back(static_cast<int>(i));
        }
    }
    return result;
}

//-----------------------------------------------------------------------------------
std::vector<std::string> OwlList::getMarkedItems() const
{
    std::vector<std::string> result;
    for (size_t i = 0; i < marked.size() && i < items.size(); ++i)
    {
        if (marked[i])
        {
            result.push_back(items[i]);
        }
    }
    return result;
}

//-----------------------------------------------------------------------------------
void OwlList::setRecordType(OwlListRecordType type)
{
    recordType = type;
}

//-----------------------------------------------------------------------------------
OwlListRecordType OwlList::getRecordType() const
{
    return recordType;
}

//-----------------------------------------------------------------------------------
void OwlList::setOnActivate(ActionCallback callback)
{
    onActivate = callback;
}

//-----------------------------------------------------------------------------------
void OwlList::ensureVisible()
{
    OwlRect bounds = getClippedBounds();
    int h = bounds.isEmpty() ? getDimensions().getHeight() : bounds.height;
    if (h <= 0)
    {
        return;
    }

    if (selectedIndex < topIndex)
    {
        topIndex = selectedIndex;
    } else if (selectedIndex >= topIndex + h)
    {
        topIndex = selectedIndex - h + 1;
    }
}

//-----------------------------------------------------------------------------------
void OwlList::paint()
{
    OwlRect bounds = getClippedBounds();
    if (bounds.isEmpty())
    {
        return;
    }

    OwlDisplay b;
    int w = bounds.width;
    int h = bounds.height;

    ensureVisible();

    bool isFocused = getState(sfSelected);
    attr_t normalAttr = getColor();

    for (int row = 0; row < h; ++row)
    {
        int itemIdx = topIndex + bounds.offsetY + row;
        bool isCurrentRow = (!items.empty() && itemIdx == selectedIndex);

        attr_t rowAttr = normalAttr;
        if (isCurrentRow)
        {
            rowAttr = isFocused ? cItemsel : (normalAttr | aReverse);
        }

        b.moveChar(kbSpace, 0, w, rowAttr);

        if (itemIdx >= 0 && itemIdx < static_cast<int>(items.size()))
        {
            std::string displayLine = items[itemIdx];
            if (selectionMode == OwlListSelectionMode::Multi)
            {
                std::string prefix = isItemMarked(itemIdx) ? "[x] " : "[ ] ";
                displayLine = prefix + displayLine;
            }

            if (bounds.offsetX < static_cast<int>(displayLine.size()))
            {
                std::string visibleSlice = displayLine.substr(
                    static_cast<size_t>(bounds.offsetX),
                    static_cast<size_t>(w)
                );
                b.moveStr(visibleSlice, 0, rowAttr);
            }
        }

        b.writeLine(bounds.screenY + row, bounds.screenX, w, 1);
    }
}

//-----------------------------------------------------------------------------------
void OwlList::handleEvent(OwlEvent* event)
{
    if (event->eventType == mouseEvent)
    {
        if (!items.empty() && containsPoint(event->mouseX, event->mouseY))
        {
            OwlRect bounds = getClippedBounds();
            int clickedIndex = topIndex + bounds.offsetY + (event->mouseY - bounds.screenY);

            if (clickedIndex >= 0 && clickedIndex < static_cast<int>(items.size()))
            {
                select();
                setSelectedIndex(clickedIndex);

                int relX = bounds.offsetX + (event->mouseX - bounds.screenX);
                if (selectionMode == OwlListSelectionMode::Multi &&
                    relX >= 0 && relX < 4)
                {
                    toggleItemMarked(clickedIndex);
                }

                event->clear();
            }
        }
        return;
    }

    if (event->eventType != keyEvent || !getState(sfSelected) || items.empty())
    {
        return;
    }

    OwlRect bounds = getClippedBounds();
    int pageStep = bounds.isEmpty() ? getDimensions().getHeight() : bounds.height;
    if (pageStep < 1)
    {
        pageStep = 1;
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

    case kbPrevPage:
        setSelectedIndex(selectedIndex - pageStep);
        event->clear();
        break;

    case kbNextPage:
        setSelectedIndex(selectedIndex + pageStep);
        event->clear();
        break;

    case kbHome:
        setSelectedIndex(0);
        event->clear();
        break;

    case kbEnd:
        setSelectedIndex(static_cast<int>(items.size()) - 1);
        event->clear();
        break;

    case kbSpace:
    case 'x':
    case kbMark:
        if (selectionMode == OwlListSelectionMode::Multi)
        {
            toggleItemMarked(selectedIndex);
        }
        event->clear();
        break;

    case kbEnter:
        if (onActivate != nullptr)
        {
            onActivate(getSelectedIndex(), getSelectedItem());
        }
        event->clear();
        break;

    default:
        // Slik losse printbare tekens in zodat ze niet doorlekken naar een OwlInputLine
        if (event->key >= 32 && event->key <= 126)
        {
            event->clear();
        }
        break;
    }
}

//-----------------------------------------------------------------------------------
size_t OwlList::dataSize() const
{
    if (selectionMode == OwlListSelectionMode::Multi)
    {
        if (recordType == OwlListRecordType::Index)
        {
            return sizeof(std::vector<int>);
        }
        return sizeof(std::vector<std::string>);
    }

    if (recordType == OwlListRecordType::Index)
    {
        return sizeof(int);
    }
    return sizeof(std::string);
}

//-----------------------------------------------------------------------------------
void OwlList::getRecord(void* rec)
{
    if (rec == nullptr)
    {
        return;
    }

    if (selectionMode == OwlListSelectionMode::Multi)
    {
        if (recordType == OwlListRecordType::Index)
        {
            *static_cast<std::vector<int>*>(rec) = getMarkedIndices();
        }
        else
        {
            *static_cast<std::vector<std::string>*>(rec) = getMarkedItems();
        }
        return;
    }

    if (recordType == OwlListRecordType::Index)
    {
        *static_cast<int*>(rec) = getSelectedIndex();
    }
    else
    {
        *static_cast<std::string*>(rec) = getSelectedItem();
    }
}

//-----------------------------------------------------------------------------------
void OwlList::setRecord(const void* rec)
{
    if (rec == nullptr)
    {
        return;
    }

    if (selectionMode == OwlListSelectionMode::Multi)
    {
        clearMarkedItems();

        if (recordType == OwlListRecordType::Index)
        {
            const std::vector<int>& indices = *static_cast<const std::vector<int>*>(rec);
            for (int idx : indices)
            {
                if (idx >= 0 && idx < static_cast<int>(marked.size()))
                {
                    marked[idx] = true;
                }
            }
        }
        else
        {
            const std::vector<std::string>& names = *static_cast<const std::vector<std::string>*>(rec);
            for (const std::string& name : names)
            {
                for (size_t i = 0; i < items.size(); ++i)
                {
                    if (items[i] == name)
                    {
                        marked[i] = true;
                    }
                }
            }
        }
        return;
    }

    if (recordType == OwlListRecordType::Index)
    {
        setSelectedIndex(*static_cast<const int*>(rec));
    }
    else
    {
        setSelectedItem(*static_cast<const std::string*>(rec));
    }
}

//-----------------------------------------------------------------------------------
size_t OwlList::dataAlign() const
{
    if (selectionMode == OwlListSelectionMode::Multi)
    {
        if (recordType == OwlListRecordType::Index)
        {
            return alignof(std::vector<int>);
        }
        return alignof(std::vector<std::string>);
    }

    if (recordType == OwlListRecordType::Index)
    {
        return alignof(int);
    }
    return alignof(std::string);
}

