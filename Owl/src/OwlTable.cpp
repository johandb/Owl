//-----------------------------------------------------------------------------------
// Program    : OwlTable.cpp
//
// Doel       : Implementation for OwlTable class (kolommen + H/V scrollen)
//
// Author     : Johan den Boer
//-----------------------------------------------------------------------------------

#define Uses_OwlTable
#define Uses_OwlWindow
#define Uses_OwlDisplay
#define Uses_OwlEvent
#define Uses_OwlKey
#define Uses_OwlColorPalette

#include <Owl.h>
#include <algorithm>

using namespace owl;

namespace
{
    std::string fitText(const std::string& text, int width)
    {
        if (width <= 0)
        {
            return "";
        }
        if (static_cast<int>(text.length()) >= width)
        {
            return text.substr(0, static_cast<size_t>(width));
        }
        return text + std::string(static_cast<size_t>(width - static_cast<int>(text.length())), ' ');
    }
}

//-----------------------------------------------------------------------------------
OwlTable::OwlTable(int x, int y, int width, int height)
    : OwlWindow(x, y, height, width, ""),
    selectedRow(0),
    selectedCol(0),
    topRow(0),
    leftCol(0),
    onActivate(nullptr)
{
    setState(sfSelectable, true);
    setState(sfTopLevel, false);
    setColor(cField);
}

//-----------------------------------------------------------------------------------
OwlTable::~OwlTable()
{
}

//-----------------------------------------------------------------------------------
void OwlTable::setColumns(const std::vector<OwlTableColumn>& cols)
{
    columns = cols;
    selectedCol = 0;
    leftCol = 0;
}

//-----------------------------------------------------------------------------------
void OwlTable::addColumn(const std::string& title, int width)
{
    columns.push_back({ title, (width < 1) ? 1 : width });
}

//-----------------------------------------------------------------------------------
void OwlTable::setRows(const std::vector<RowRow>& newRows)
{
    rows = newRows;
    selectedRow = 0;
    topRow = 0;
}

//-----------------------------------------------------------------------------------
void OwlTable::addRow(const RowRow& row)
{
    rows.push_back(row);
}

//-----------------------------------------------------------------------------------
void OwlTable::clearRows()
{
    rows.clear();
    selectedRow = 0;
    topRow = 0;
}

//-----------------------------------------------------------------------------------
const std::vector<OwlTable::RowRow>& OwlTable::getRows() const
{
    return rows;
}

//-----------------------------------------------------------------------------------
int OwlTable::getSelectedRow() const
{
    return rows.empty() ? -1 : selectedRow;
}

//-----------------------------------------------------------------------------------
void OwlTable::setSelectedRow(int row)
{
    if (rows.empty())
    {
        selectedRow = 0;
        topRow = 0;
        return;
    }

    selectedRow = std::max(0, std::min(row, static_cast<int>(rows.size()) - 1));
    ensureVisible();
}

//-----------------------------------------------------------------------------------
int OwlTable::getSelectedCol() const
{
    return columns.empty() ? -1 : selectedCol;
}

//-----------------------------------------------------------------------------------
void OwlTable::setSelectedCol(int col)
{
    if (columns.empty())
    {
        selectedCol = 0;
        leftCol = 0;
        return;
    }

    selectedCol = std::max(0, std::min(col, static_cast<int>(columns.size()) - 1));
    ensureVisible();
}

//-----------------------------------------------------------------------------------
std::string OwlTable::getCell(int row, int col) const
{
    if (row < 0 || row >= static_cast<int>(rows.size()) || col < 0)
    {
        return "";
    }
    if (col >= static_cast<int>(rows[row].size()))
    {
        return "";
    }
    return rows[row][col];
}

//-----------------------------------------------------------------------------------
void OwlTable::setOnActivate(ActivateCallback callback)
{
    onActivate = callback;
}

//-----------------------------------------------------------------------------------
int OwlTable::getColStartOffset(int col) const
{
    int offset = 0;
    for (int i = 0; i < col && i < static_cast<int>(columns.size()); ++i)
    {
        offset += columns[i].width;
        if (i + 1 < static_cast<int>(columns.size()))
        {
            offset += 3; // " | " tussen kolommen
        }
    }
    return offset;
}

//-----------------------------------------------------------------------------------
int OwlTable::getColEndOffset(int col) const
{
    if (col < 0 || col >= static_cast<int>(columns.size()))
    {
        return 0;
    }
    return getColStartOffset(col) + columns[col].width;
}

//-----------------------------------------------------------------------------------
std::string OwlTable::buildHeaderLine() const
{
    std::string line;
    for (size_t i = 0; i < columns.size(); ++i)
    {
        if (i > 0)
        {
            line += " | ";
        }
        line += fitText(columns[i].title, columns[i].width);
    }
    return line;
}

//-----------------------------------------------------------------------------------
std::string OwlTable::buildSeparatorLine() const
{
    std::string line;
    for (size_t i = 0; i < columns.size(); ++i)
    {
        if (i > 0)
        {
            line += "-+-";
        }
        line += std::string(static_cast<size_t>(columns[i].width), '-');
    }
    return line;
}

//-----------------------------------------------------------------------------------
std::string OwlTable::buildDataLine(int rowIndex) const
{
    std::string line;
    for (size_t i = 0; i < columns.size(); ++i)
    {
        if (i > 0)
        {
            line += " | ";
        }
        line += fitText(getCell(rowIndex, static_cast<int>(i)), columns[i].width);
    }
    return line;
}

//-----------------------------------------------------------------------------------
void OwlTable::ensureVisible()
{
    OwlDimension dim = getDimensions();
    int w = dim.getWidth();
    int dataHeight = std::max(1, dim.getHeight() - 2);

    // Verticaal scrollen
    if (selectedRow < topRow)
    {
        topRow = selectedRow;
    }
    else if (selectedRow >= topRow + dataHeight)
    {
        topRow = selectedRow - dataHeight + 1;
    }

    // Horizontaal scrollen zodat de actieve kolom altijd in beeld valt
    if (!columns.empty() && w > 0)
    {
        int colStart = getColStartOffset(selectedCol);
        int colEnd = getColEndOffset(selectedCol);

        if (colStart < leftCol)
        {
            leftCol = colStart;
        }
        else if (colEnd > leftCol + w)
        {
            leftCol = std::max(0, colEnd - w);
        }
    }
}

//-----------------------------------------------------------------------------------
void OwlTable::paint()
{
    OwlDisplay b;
    OwlDimension dim = getDimensions();
    int w = dim.getWidth();
    int h = dim.getHeight();
    if (w <= 0 || h <= 0)
    {
        return;
    }

    int screenX = dim.getX();
    int screenY = dim.getY();
    if (parent != nullptr)
    {
        OwlDimension pDim = parent->getDimensions();
        screenX += pDim.getX();
        screenY += pDim.getY();
    }

    ensureVisible();

    auto sliceLine = [&](const std::string& full) -> std::string
    {
        if (leftCol >= static_cast<int>(full.length()))
        {
            return "";
        }
        return full.substr(static_cast<size_t>(leftCol), static_cast<size_t>(w));
    };

    bool isFocused = getState(sfSelected);
    attr_t normalAttr = mapColor(palField, getColor());
    attr_t headerAttr = mapColor(palHeader, cMenu);
    attr_t selRowAttr = mapColor(palFieldSelected, cItemsel);

    // 1. Kopregel
    b.moveChar(kbSpace, 0, w, headerAttr);
    b.moveStr(sliceLine(buildHeaderLine()), 0, headerAttr);
    b.writeLine(screenY, screenX, w, 1);

    if (h == 1)
    {
        return;
    }

    // 2. Scheidingslijn onder kopregel
    b.moveChar(kbSpace, 0, w, normalAttr);
    b.moveStr(sliceLine(buildSeparatorLine()), 0, normalAttr);
    b.writeLine(screenY + 1, screenX, w, 1);

    // 3. Zichtbare datarijen
    int dataHeight = h - 2;
    for (int i = 0; i < dataHeight; ++i)
    {
        int rowIdx = topRow + i;
        bool isCurrentRow = (!rows.empty() && rowIdx == selectedRow);
        attr_t rowAttr = isCurrentRow ? (isFocused ? selRowAttr : (normalAttr | aReverse)) : normalAttr;

        b.moveChar(kbSpace, 0, w, rowAttr);
        if (rowIdx >= 0 && rowIdx < static_cast<int>(rows.size()))
        {
            std::string full = buildDataLine(rowIdx);
            b.moveStr(sliceLine(full), 0, rowAttr);

            // Markeer de actieve cel extra duidelijk als de tabel focus heeft
            if (isCurrentRow && isFocused && !columns.empty())
            {
                int cellStart = std::max(leftCol, getColStartOffset(selectedCol));
                int cellEnd = std::min(leftCol + w, getColEndOffset(selectedCol));
                if (cellEnd > cellStart)
                {
                    int visOffset = cellStart - leftCol;
                    int visLen = cellEnd - cellStart;
                    std::string cellSlice = full.substr(static_cast<size_t>(cellStart), static_cast<size_t>(visLen));
                    b.moveStr(cellSlice, visOffset, normalAttr | aReverse);
                }
            }
        }

        b.writeLine(screenY + 2 + i, screenX, w, 1);
    }
}

//-----------------------------------------------------------------------------------
void OwlTable::handleEvent(OwlEvent* event)
{
    if (event->eventType == mouseEvent)
    {
        if (containsPoint(event->mouseX, event->mouseY))
        {
            int screenX = getDimensions().getX();
            int screenY = getDimensions().getY();
            if (parent != nullptr)
            {
                OwlDimension pDim = parent->getDimensions();
                screenX += pDim.getX();
                screenY += pDim.getY();
            }

            select();

            int dataOffset = event->mouseY - (screenY + 2);
            if (!rows.empty() && dataOffset >= 0)
            {
                int clickedRow = topRow + dataOffset;
                if (clickedRow >= 0 && clickedRow < static_cast<int>(rows.size()))
                {
                    setSelectedRow(clickedRow);
                }
            }

            if (!columns.empty())
            {
                int fullX = leftCol + (event->mouseX - screenX);
                for (int col = 0; col < static_cast<int>(columns.size()); ++col)
                {
                    if (fullX >= getColStartOffset(col) && fullX < getColEndOffset(col))
                    {
                        setSelectedCol(col);
                        break;
                    }
                }
            }

            event->clear();
        }
        return;
    }

    if (event->eventType != keyEvent || !getState(sfSelected))
    {
        return;
    }

    int pageStep = std::max(1, getDimensions().getHeight() - 2);

    switch (event->key)
    {
    case kbUp:
        setSelectedRow(selectedRow - 1);
        event->clear();
        break;

    case kbDown:
        setSelectedRow(selectedRow + 1);
        event->clear();
        break;

    case kbPrevPage:
        setSelectedRow(selectedRow - pageStep);
        event->clear();
        break;

    case kbNextPage:
        setSelectedRow(selectedRow + pageStep);
        event->clear();
        break;

    case kbLeft:
        setSelectedCol(selectedCol - 1);
        event->clear();
        break;

    case kbRight:
        setSelectedCol(selectedCol + 1);
        event->clear();
        break;

    case kbHome:
        setSelectedCol(0);
        event->clear();
        break;

    case kbEnd:
        if (!columns.empty())
        {
            setSelectedCol(static_cast<int>(columns.size()) - 1);
        }
        event->clear();
        break;

    case kbReturn:
    case kbEnter:
    case KEY_ENTER:
        if (onActivate != nullptr && !rows.empty() && !columns.empty())
        {
            onActivate(selectedRow, selectedCol, getCell(selectedRow, selectedCol));
        }
        event->clear();
        break;

    default:
        // Voorkom dat losse letters doorlekken naar een OwlInputLine in hetzelfde venster
        if (event->key >= 32 && event->key <= 126)
        {
            event->clear();
        }
        break;
    }
}

//-----------------------------------------------------------------------------------
size_t OwlTable::dataSize() const
{
    return sizeof(int);
}

//-----------------------------------------------------------------------------------
size_t OwlTable::dataAlign() const
{
    return alignof(int);
}

//-----------------------------------------------------------------------------------
void OwlTable::getRecord(void* rec)
{
    if (rec != nullptr)
    {
        *static_cast<int*>(rec) = getSelectedRow();
    }
}

//-----------------------------------------------------------------------------------
void OwlTable::setRecord(const void* rec)
{
    if (rec != nullptr)
    {
        setSelectedRow(*static_cast<const int*>(rec));
    }
}
