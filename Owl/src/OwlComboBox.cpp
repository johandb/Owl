//-----------------------------------------------------------------------------------
// Program    : OwlComboBox.cpp
//
// Doel       : Implementation for OwlComboBox class
// 
// Auteur     : Johan den Boer
//-----------------------------------------------------------------------------------

//-----------------------------------------------------------------------------------
#define Uses_OwlComboBox
#define Uses_OwlWindow
#define Uses_OwlEvent
#define Uses_OwlColorPalette

#include <Owl.h>

#include <algorithm>
#include <cctype>
#include <cstring>

using namespace owl;

namespace
{
    std::string toLowerAscii(std::string s)
    {
        std::transform(s.begin(), s.end(), s.begin(), [](unsigned char c)
        {
            return static_cast<char>(std::tolower(c));
        });
        return s;
    }
}

//-----------------------------------------------------------------------------------
OwlComboBox::OwlComboBox(int x, int y, int h, int w, std::string title, bool editable)
    : OwlWindow(x, y, std::max(3, h), std::max(4, w), title),
    editable_(editable)
{
    setColor(cWindow);
    setState(sfSelectable, true);
}

//-----------------------------------------------------------------------------------
void OwlComboBox::addItem(const std::string& item)
{
    items_.push_back(item);
    if (selectedIndex_ == -1 && !editable_)
    {
        selectedIndex_ = 0;
        inputText_ = items_[0];
    }
    rebuildFilter();
}

//-----------------------------------------------------------------------------------
void OwlComboBox::setItems(const std::vector<std::string>& items)
{
    items_ = items;
    selectedIndex_ = items_.empty() ? -1 : 0;
    inputText_ = (selectedIndex_ >= 0) ? items_[selectedIndex_] : "";
    highlightPos_ = 0;
    scrollOffset_ = 0;
    rebuildFilter();
}

//-----------------------------------------------------------------------------------
void OwlComboBox::clearItems()
{
    items_.clear();
    visibleIndices_.clear();
    selectedIndex_ = -1;
    highlightPos_ = 0;
    scrollOffset_ = 0;
    if (!editable_)
    {
        inputText_.clear();
    }
}

//-----------------------------------------------------------------------------------
void OwlComboBox::setSelectedIndex(int index)
{
    if (index < -1 || index >= static_cast<int>(items_.size()))
    {
        return;
    }
    selectedIndex_ = index;
    inputText_ = (index >= 0) ? items_[index] : "";
}

//-----------------------------------------------------------------------------------
std::string OwlComboBox::text() const
{
    if (editable_)
    {
        return inputText_;
    }
    return (selectedIndex_ >= 0) ? items_[selectedIndex_] : "";
}

//-----------------------------------------------------------------------------------
void OwlComboBox::setText(const std::string& value)
{
    inputText_ = value;
    auto it = std::find(items_.begin(), items_.end(), value);
    selectedIndex_ = (it != items_.end())
        ? static_cast<int>(std::distance(items_.begin(), it))
        : -1;
    rebuildFilter();
}

//-----------------------------------------------------------------------------------
void OwlComboBox::open()
{
    open_ = true;
    rebuildFilter();
    highlightPos_ = 0;
    for (std::size_t i = 0; i < visibleIndices_.size(); ++i)
    {
        if (visibleIndices_[i] == selectedIndex_)
        {
            highlightPos_ = static_cast<int>(i);
            break;
        }
    }
    int maxDropRows = std::max(1, getDimensions().getHeight() - 2);
    ensureHighlightVisible(maxDropRows);
}

//-----------------------------------------------------------------------------------
void OwlComboBox::close(bool commitHighlight)
{
    if (commitHighlight && open_ && !visibleIndices_.empty())
    {
        commitSelection(visibleIndices_[highlightPos_]);
        return;
    }
    open_ = false;
}

//-----------------------------------------------------------------------------------
void OwlComboBox::rebuildFilter()
{
    visibleIndices_.clear();
    if (!editable_ || inputText_.empty())
    {
        visibleIndices_.reserve(items_.size());
        for (int i = 0; i < static_cast<int>(items_.size()); ++i)
        {
            visibleIndices_.push_back(i);
        }
    } else
    {
        const std::string needle = toLowerAscii(inputText_);
        for (int i = 0; i < static_cast<int>(items_.size()); ++i)
        {
            if (toLowerAscii(items_[i]).find(needle) != std::string::npos)
            {
                visibleIndices_.push_back(i);
            }
        }
    }

    if (highlightPos_ >= static_cast<int>(visibleIndices_.size()))
    {
        highlightPos_ = visibleIndices_.empty()
            ? 0
            : static_cast<int>(visibleIndices_.size()) - 1;
    }
    int maxDropRows = std::max(1, getDimensions().getHeight() - 2);
    ensureHighlightVisible(maxDropRows);
}

//-----------------------------------------------------------------------------------
void OwlComboBox::ensureHighlightVisible(int maxDropRows)
{
    if (highlightPos_ < scrollOffset_)
    {
        scrollOffset_ = highlightPos_;
    } else if (highlightPos_ >= scrollOffset_ + maxDropRows)
    {
        scrollOffset_ = highlightPos_ - maxDropRows + 1;
    }
    if (scrollOffset_ < 0)
    {
        scrollOffset_ = 0;
    }
}

//-----------------------------------------------------------------------------------
void OwlComboBox::commitSelection(int itemIndex)
{
    selectedIndex_ = itemIndex;
    inputText_ = items_[itemIndex];
    open_ = false;
    if (onChange_)
    {
        onChange_(selectedIndex_, inputText_);
    }
}

//-----------------------------------------------------------------------------------
std::string OwlComboBox::fitText(const std::string& s, int maxCols) const
{
    if (maxCols <= 0)
    {
        return "";
    }
    if (static_cast<int>(s.length()) >= maxCols)
    {
        return s.substr(0, static_cast<std::size_t>(maxCols));
    }
    return s + std::string(static_cast<std::size_t>(maxCols) - s.length(), ' ');
}

//-----------------------------------------------------------------------------------
void OwlComboBox::handleEvent(OwlEvent* event)
{
    if (event == nullptr || getState(sfDisabled))
    {
        return;
    }

    OwlWindow::handleEvent(event);
    if (event->eventType == noEvent)
    {
        return;
    }

    if (event->eventType == keyEvent)
    {
        handleKeyEvent(event);
    } else if (event->eventType == mouseEvent)
    {
        handleMouseEvent(event);
    }
}

//-----------------------------------------------------------------------------------
void OwlComboBox::handleKeyEvent(OwlEvent* event)
{
    int maxDropRows = std::max(1, getDimensions().getHeight() - 2);

    switch (event->key)
    {
    case kbDown:
        if (!open_)
        {
            open();
        } else if (!visibleIndices_.empty())
        {
            highlightPos_ = (highlightPos_ + 1) % static_cast<int>(visibleIndices_.size());
            ensureHighlightVisible(maxDropRows);
        }
        event->clear();
        break;

    case kbUp:
        if (open_ && !visibleIndices_.empty())
        {
            int count = static_cast<int>(visibleIndices_.size());
            highlightPos_ = (highlightPos_ - 1 + count) % count;
            ensureHighlightVisible(maxDropRows);
            event->clear();
        }
        break;

    case kbEnter:
    case kbReturn:
    case kbKeyEnter:
        if (open_)
        {
            close(true);
        } else
        {
            open();
        }
        event->clear();
        break;

    case kbEsc: // Escape
        if (open_)
        {
            close(false);
            event->clear();
        }
        break;

    case kbBackspace:
        if (editable_ && !inputText_.empty())
        {
            inputText_.pop_back();
            open_ = true;
            highlightPos_ = 0;
            rebuildFilter();
            event->clear();
        }
        break;

    default:
        if (editable_ && event->key >= 32 && event->key <= 126)
        {
            inputText_.push_back(static_cast<char>(event->key));
            open_ = true;
            highlightPos_ = 0;
            rebuildFilter();
            event->clear();
        }
        break;
    }
}

//-----------------------------------------------------------------------------------
void OwlComboBox::handleMouseEvent(OwlEvent* event)
{
    OwlDimension dim = getDimensions();
    int x = dim.getX();
    int y = dim.getY();
    int w = dim.getWidth();
    int h = dim.getHeight();

    // Bepaal schermpositie als dim nog relatief staat t.o.v. parent
    int absX = x;
    int absY = y;
    if (parent != nullptr)
    {
        OwlDimension pDim = parent->getDimensions();
        if (absX < pDim.getX() || absY < pDim.getY())
        {
            absX += pDim.getX();
            absY += pDim.getY();
        }
    }

    // Ondersteun zowel absolute schermcoördinaten als lokale coördinaten
    int mx = event->mouseX;
    int my = event->mouseY;
    bool matchAbs = (mx >= absX && mx < absX + w);
    bool matchRel = (mx >= x && mx < x + w);

    int baseY = matchAbs ? absY : y;
    bool insideX = matchAbs || matchRel;

    // 1. Klik op de bovenste regel: dropdown openen of sluiten
    if (insideX && my == baseY)
    {
        if (parent != nullptr)
        {
            parent->setFocus(this);
        }
        if (open_)
        {
            close(false);
        } else
        {
            open();
        }
        event->clear();
        return;
    }

    // 2. Klik op een zichtbaar item in de uitklaplijst
    if (open_)
    {
        int maxDropRows = std::max(1, h - 2);
        int total = static_cast<int>(visibleIndices_.size());
        int rows = std::min(maxDropRows, total);

        if (insideX && my >= baseY + 1 && my < baseY + 1 + rows)
        {
            int visIdx = scrollOffset_ + (my - (baseY + 1));
            if (visIdx >= 0 && visIdx < total)
            {
                commitSelection(visibleIndices_[visIdx]);
                event->clear();
                return;
            }
        }

        close(false);
    }
}

//-----------------------------------------------------------------------------------
void OwlComboBox::paint()
{
    OwlDisplay b;
    OwlDimension dimension = getDimensions();

    bool isActive = getState(sfSelected) || getState(sfFocused);
    attr_t bgAttr = mapColor(palBackground, getColor());
    attr_t frameAttr = mapColor(palBorder, COLOR_PAIR(4));
    if (isActive)
    {
        frameAttr = mapColor(palActiveBorder, frameAttr);
    }
    attr_t highlightAttr = bgAttr | A_REVERSE;
    attr_t ll = isActive ? owlDoubleLL : owlSingleLL;
    attr_t lr = isActive ? owlDoubleLR : owlSingleLR;
    attr_t hl = isActive ? owlDoubleHL : owlSingleHL;
    attr_t vl = isActive ? owlDoubleVL : owlSingleVL;
    int x = dimension.getX();
    int y = dimension.getY();
    if (parent != nullptr)
    {
        OwlDimension pDim = parent->getDimensions();
        // Alleen optellen als dimension nog relatief binnen parent staat
        if (x < pDim.getX() || y < pDim.getY())
        {
            x += pDim.getX();
            y += pDim.getY();
        }
    }
    int w = dimension.getWidth();
    int h = dimension.getHeight();
    int innerWidth = std::max(0, w - 2);

    // 1. Bovenste regel: geselecteerde waarde + uitklap-indicator
    std::string field = fitText(text(), innerWidth) + (open_ ? " -" : " +");
    b.moveChar(kbSpace, 0, w, isActive ? highlightAttr : bgAttr);
    b.moveStr(field, 0, isActive ? highlightAttr : bgAttr);
    b.writeLine(y, x, w, 1);
    if (!open_)
    {
        return;
    }
    // 2. Dropdown-regels
    int maxDropRows = std::max(1, h - 2);
    int total = static_cast<int>(visibleIndices_.size());
    int rows = std::max(1, std::min(maxDropRows, total));
    for (int r = 0; r < rows; ++r)
    {
        int visIdx = scrollOffset_ + r;
        bool isHighlighted = (total > 0 && visIdx == highlightPos_);
        attr_t rowAttr = isHighlighted ? highlightAttr : bgAttr;
        std::string label = (total == 0)
            ? fitText("(geen items)", innerWidth)
            : fitText(items_[visibleIndices_[visIdx]], innerWidth);
        b.moveChar(vl, 0, 1, frameAttr);
        b.moveChar(kbSpace, 1, innerWidth, rowAttr);
        b.moveStr(label, 1, rowAttr);
        b.moveChar(vl, w - 1, 1, frameAttr);
        b.writeLine(y + 1 + r, x, w, 1);
    }
    // 3. Onderrand van de uitklaplijst
    b.moveChar(ll, 0, 1, frameAttr);
    b.moveChar(hl, 1, w - 2, frameAttr);
    b.moveChar(lr, w - 1, 1, frameAttr);
    b.writeLine(y + 1 + rows, x, w, 1);
}

//-----------------------------------------------------------------------------------
size_t OwlComboBox::dataSize() const
{
    return sizeof(int);
}

//-----------------------------------------------------------------------------------
size_t OwlComboBox::dataAlign() const
{
    return alignof(int);
}

//-----------------------------------------------------------------------------------
void OwlComboBox::getRecord(void* rec)
{
    if (rec == nullptr)
    {
        return;
    }
    int value = selectedIndex_;
    std::memcpy(rec, &value, sizeof(int));
}

//-----------------------------------------------------------------------------------
void OwlComboBox::setRecord(const void* rec)
{
    if (rec == nullptr)
    {
        return;
    }
    int value = -1;
    std::memcpy(&value, rec, sizeof(int));
    setSelectedIndex(value);
}
