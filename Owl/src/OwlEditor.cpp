//-----------------------------------------------------------------------------------
// Program   : OwlEditor.cpp
//
// Doel      : Implementation for OwlEditor class
//
// Author    : Johan den Boer
//-----------------------------------------------------------------------------------

#define Uses_OwlWindow
#define Uses_OwlEditor
#define Uses_OwlDisplay
#define Uses_OwlEvent
#define Uses_OwlKey
#define Uses_OwlColorPalette

#include <Owl.h>
#include <fstream>
#include <sstream>

using namespace owl;

std::string OwlEditor::clipboard;

//-----------------------------------------------------------------------------------
OwlEditor::OwlEditor(int x, int y, int height, int width)
    : OwlWindow(x, y, height, width, ""),
      cursorRow(0),
      cursorCol(0),
      topRow(0),
      leftCol(0),
      modified(false),
      selecting(false),
      anchorRow(0),
      anchorCol(0)
{
    lines.push_back("");
    setState(sfSelectable, true);
    setColor(cWindow);
}

//-----------------------------------------------------------------------------------
OwlEditor::~OwlEditor()
{
}

//-----------------------------------------------------------------------------------
void OwlEditor::setText(const std::string& text)
{
    lines.clear();
    std::string current;

    for (size_t i = 0; i < text.size(); ++i)
    {
        char ch = text[i];
        if (ch == '\r')
        {
            continue;
        }
        if (ch == '\n')
        {
            lines.push_back(current);
            current.clear();
        }
        else if (ch == '\t')
        {
            current.append(4, ' ');
        }
        else
        {
            current.push_back(ch);
        }
    }
    lines.push_back(current);

    cursorRow = 0;
    cursorCol = 0;
    topRow = 0;
    leftCol = 0;
    modified = false;
    selecting = false;
    anchorRow = 0;
    anchorCol = 0;
}

//-----------------------------------------------------------------------------------
std::string OwlEditor::getText() const
{
    std::ostringstream out;
    for (size_t i = 0; i < lines.size(); ++i)
    {
        if (i > 0)
        {
            out << '\n';
        }
        out << lines[i];
    }
    return out.str();
}

//-----------------------------------------------------------------------------------
void OwlEditor::clear()
{
    lines.clear();
    lines.push_back("");
    cursorRow = 0;
    cursorCol = 0;
    topRow = 0;
    leftCol = 0;
    modified = false;
    filePath.clear();
    selecting = false;
    anchorRow = 0;
    anchorCol = 0;
}

//-----------------------------------------------------------------------------------
bool OwlEditor::loadFromFile(const std::string& path)
{
    std::ifstream in(path.c_str(), std::ios::in | std::ios::binary);
    if (!in.is_open())
    {
        return false;
    }

    std::ostringstream buffer;
    buffer << in.rdbuf();
    setText(buffer.str());
    filePath = path;
    modified = false;
    return true;
}

//-----------------------------------------------------------------------------------
bool OwlEditor::saveToFile(const std::string& path)
{
    std::string target = path.empty() ? filePath : path;
    if (target.empty())
    {
        return false;
    }

    std::ofstream out(target.c_str(), std::ios::out | std::ios::binary | std::ios::trunc);
    if (!out.is_open())
    {
        return false;
    }

    out << getText();
    if (!out.good())
    {
        return false;
    }

    filePath = target;
    modified = false;
    return true;
}

//-----------------------------------------------------------------------------------
bool OwlEditor::isModified() const
{
    return modified;
}

//-----------------------------------------------------------------------------------
void OwlEditor::setModified(bool flag)
{
    modified = flag;
}

//-----------------------------------------------------------------------------------
const std::string& OwlEditor::getFilePath() const
{
    return filePath;
}

//-----------------------------------------------------------------------------------
int OwlEditor::getCursorRow() const
{
    return cursorRow;
}

//-----------------------------------------------------------------------------------
int OwlEditor::getCursorCol() const
{
    return cursorCol;
}

//-----------------------------------------------------------------------------------
bool OwlEditor::hasSelection() const
{
    return selecting && (anchorRow != cursorRow || anchorCol != cursorCol);
}

//-----------------------------------------------------------------------------------
void OwlEditor::clearSelection()
{
    selecting = false;
}

//-----------------------------------------------------------------------------------
void OwlEditor::toggleSelectionAnchor()
{
    if (selecting)
    {
        selecting = false;
    }
    else
    {
        selecting = true;
        anchorRow = cursorRow;
        anchorCol = cursorCol;
    }
}

//-----------------------------------------------------------------------------------
bool OwlEditor::getOrderedSelection(int& startRow, int& startCol, int& endRow, int& endCol) const
{
    if (!hasSelection())
    {
        return false;
    }

    if (anchorRow < cursorRow || (anchorRow == cursorRow && anchorCol <= cursorCol))
    {
        startRow = anchorRow;
        startCol = anchorCol;
        endRow = cursorRow;
        endCol = cursorCol;
    }
    else
    {
        startRow = cursorRow;
        startCol = cursorCol;
        endRow = anchorRow;
        endCol = anchorCol;
    }
    return true;
}

//-----------------------------------------------------------------------------------
std::string OwlEditor::getSelectedText() const
{
    int sRow = 0;
    int sCol = 0;
    int eRow = 0;
    int eCol = 0;
    if (!getOrderedSelection(sRow, sCol, eRow, eCol))
    {
        return "";
    }

    if (sRow == eRow)
    {
        return lines[static_cast<size_t>(sRow)].substr(
            static_cast<size_t>(sCol),
            static_cast<size_t>(eCol - sCol)
        );
    }

    std::ostringstream out;
    out << lines[static_cast<size_t>(sRow)].substr(static_cast<size_t>(sCol)) << '\n';
    for (int r = sRow + 1; r < eRow; ++r)
    {
        out << lines[static_cast<size_t>(r)] << '\n';
    }
    out << lines[static_cast<size_t>(eRow)].substr(0, static_cast<size_t>(eCol));
    return out.str();
}

//-----------------------------------------------------------------------------------
void OwlEditor::deleteSelection()
{
    int sRow = 0;
    int sCol = 0;
    int eRow = 0;
    int eCol = 0;
    if (!getOrderedSelection(sRow, sCol, eRow, eCol))
    {
        selecting = false;
        return;
    }

    std::string prefix = lines[static_cast<size_t>(sRow)].substr(0, static_cast<size_t>(sCol));
    std::string suffix = lines[static_cast<size_t>(eRow)].substr(static_cast<size_t>(eCol));
    lines[static_cast<size_t>(sRow)] = prefix + suffix;

    if (eRow > sRow)
    {
        lines.erase(lines.begin() + sRow + 1, lines.begin() + eRow + 1);
    }

    cursorRow = sRow;
    cursorCol = sCol;
    selecting = false;
    modified = true;
}

//-----------------------------------------------------------------------------------
void OwlEditor::insertTextAtCursor(const std::string& text)
{
    for (size_t i = 0; i < text.size(); ++i)
    {
        char ch = text[i];
        if (ch == '\r')
        {
            continue;
        }
        if (ch == '\n')
        {
            insertNewLine();
        }
        else if (ch == '\t')
        {
            for (int t = 0; t < 4; ++t)
            {
                insertChar(' ');
            }
        }
        else
        {
            insertChar(ch);
        }
    }
}

//-----------------------------------------------------------------------------------
void OwlEditor::copySelection()
{
    if (hasSelection())
    {
        clipboard = getSelectedText();
    }
}

//-----------------------------------------------------------------------------------
void OwlEditor::cutSelection()
{
    if (hasSelection())
    {
        clipboard = getSelectedText();
        deleteSelection();
    }
}

//-----------------------------------------------------------------------------------
void OwlEditor::pasteClipboard()
{
    if (clipboard.empty())
    {
        return;
    }
    if (hasSelection())
    {
        deleteSelection();
    }
    insertTextAtCursor(clipboard);
}

//-----------------------------------------------------------------------------------
void OwlEditor::ensureCursorVisible()
{
    OwlDimension dim = getDimensions();
    int viewH = dim.getHeight();
    int viewW = dim.getWidth();
    if (viewH <= 0 || viewW <= 0)
    {
        return;
    }

    if (cursorRow < topRow)
    {
        topRow = cursorRow;
    }
    else if (cursorRow >= topRow + viewH)
    {
        topRow = cursorRow - viewH + 1;
    }

    if (cursorCol < leftCol)
    {
        leftCol = cursorCol;
    }
    else if (cursorCol >= leftCol + viewW)
    {
        leftCol = cursorCol - viewW + 1;
    }
}

//-----------------------------------------------------------------------------------
void OwlEditor::insertChar(char ch)
{
    if (hasSelection())
    {
        deleteSelection();
    }
    std::string& line = lines[static_cast<size_t>(cursorRow)];
    line.insert(static_cast<size_t>(cursorCol), 1, ch);
    ++cursorCol;
    modified = true;
}

//-----------------------------------------------------------------------------------
void OwlEditor::insertNewLine()
{
    if (hasSelection())
    {
        deleteSelection();
    }
    std::string& line = lines[static_cast<size_t>(cursorRow)];
    std::string tail = line.substr(static_cast<size_t>(cursorCol));
    line.erase(static_cast<size_t>(cursorCol));
    lines.insert(lines.begin() + cursorRow + 1, tail);
    ++cursorRow;
    cursorCol = 0;
    modified = true;
}

//-----------------------------------------------------------------------------------
void OwlEditor::handleBackspace()
{
    if (hasSelection())
    {
        deleteSelection();
        return;
    }

    if (cursorCol > 0)
    {
        std::string& line = lines[static_cast<size_t>(cursorRow)];
        line.erase(static_cast<size_t>(cursorCol - 1), 1);
        --cursorCol;
        modified = true;
    }
    else if (cursorRow > 0)
    {
        std::string current = lines[static_cast<size_t>(cursorRow)];
        lines.erase(lines.begin() + cursorRow);
        --cursorRow;
        cursorCol = static_cast<int>(lines[static_cast<size_t>(cursorRow)].size());
        lines[static_cast<size_t>(cursorRow)] += current;
        modified = true;
    }
}

//-----------------------------------------------------------------------------------
void OwlEditor::handleDelete()
{
    if (hasSelection())
    {
        deleteSelection();
        return;
    }

    std::string& line = lines[static_cast<size_t>(cursorRow)];
    if (cursorCol < static_cast<int>(line.size()))
    {
        line.erase(static_cast<size_t>(cursorCol), 1);
        modified = true;
    }
    else if (cursorRow + 1 < static_cast<int>(lines.size()))
    {
        line += lines[static_cast<size_t>(cursorRow + 1)];
        lines.erase(lines.begin() + cursorRow + 1);
        modified = true;
    }
}

//-----------------------------------------------------------------------------------
//-----------------------------------------------------------------------------------
void OwlEditor::paint()
{
    OwlRect bounds = getClippedBounds();
    if (bounds.isEmpty())
    {
        return;
    }

    OwlDisplay b;
    int x = bounds.screenX;
    int y = bounds.screenY;
    int w = bounds.width;
    int h = bounds.height;

    attr_t textAttr = mapColor(palText, getColor());
    attr_t selAttr = textAttr | A_REVERSE;
    attr_t cursorAttr = textAttr | A_REVERSE;

    int sRow = 0;
    int sCol = 0;
    int eRow = 0;
    int eCol = 0;
    bool activeSel = getOrderedSelection(sRow, sCol, eRow, eCol);

    int effLeftCol = leftCol + bounds.offsetX;

    for (int row = 0; row < h; ++row)
    {
        b.moveChar(kbSpace, 0, w, textAttr);

        int lineIdx = topRow + bounds.offsetY + row;
        if (lineIdx >= 0 && lineIdx < static_cast<int>(lines.size()))
        {
            const std::string& line = lines[static_cast<size_t>(lineIdx)];
            if (effLeftCol < static_cast<int>(line.size()))
            {
                std::string slice = line.substr(
                    static_cast<size_t>(effLeftCol),
                    static_cast<size_t>(w)
                );
                b.moveStr(slice, 0, textAttr);
            }

            if (activeSel && lineIdx >= sRow && lineIdx <= eRow)
            {
                int lineLen = static_cast<int>(line.size());
                int fromCol = (lineIdx == sRow) ? sCol : 0;
                int toCol = (lineIdx == eRow) ? eCol : (lineLen + 1);

                int visFrom = (fromCol > effLeftCol) ? fromCol : effLeftCol;
                int visTo = (toCol < effLeftCol + w) ? toCol : (effLeftCol + w);
                for (int c = visFrom; c < visTo; ++c)
                {
                    char ch = (c < lineLen) ? line[static_cast<size_t>(c)] : ' ';
                    b.moveChar(static_cast<unsigned char>(ch), c - effLeftCol, 1, selAttr);
                }
            }

            if (lineIdx == cursorRow && (getState(sfFocused) || getState(sfSelected)))
            {
                int screenCol = cursorCol - effLeftCol;
                if (screenCol >= 0 && screenCol < w)
                {
                    char under = (cursorCol < static_cast<int>(line.size()))
                        ? line[static_cast<size_t>(cursorCol)]
                        : ' ';
                    b.moveChar(static_cast<unsigned char>(under), screenCol, 1, cursorAttr);
                }
            }
        }

        b.writeLine(y + row, x, w, 1);
    }
}

//-----------------------------------------------------------------------------------
void OwlEditor::onResize(int oldW, int oldH, int newW, int newH)
{
    OwlWindow::onResize(oldW, oldH, newW, newH);
    ensureCursorVisible();
}

//-----------------------------------------------------------------------------------
void OwlEditor::handleEvent(OwlEvent* event)
{
    if (event->eventType == mouseEvent)
    {
        OwlDimension dim = getDimensions();
        int screenX = dim.getX();
        int screenY = dim.getY();
        for (OwlWindow* p = getParent(); p != nullptr; p = p->getParent())
        {
            screenX += p->getDimensions().getX();
            screenY += p->getDimensions().getY();
        }

        if (!lines.empty() &&
            event->mouseX >= screenX && event->mouseX < screenX + dim.getWidth() &&
            event->mouseY >= screenY && event->mouseY < screenY + dim.getHeight())
        {
            select();
            clearSelection();

            int clickedRow = topRow + (event->mouseY - screenY);
            int maxRow = static_cast<int>(lines.size()) - 1;
            if (clickedRow < 0)
            {
                clickedRow = 0;
            }
            else if (clickedRow > maxRow)
            {
                clickedRow = maxRow;
            }
            cursorRow = clickedRow;

            int clickedCol = leftCol + (event->mouseX - screenX);
            int lineLen = static_cast<int>(lines[static_cast<size_t>(cursorRow)].size());
            if (clickedCol < 0)
            {
                clickedCol = 0;
            }
            else if (clickedCol > lineLen)
            {
                clickedCol = lineLen;
            }
            cursorCol = clickedCol;

            ensureCursorVisible();
            event->clear();
        }
        return;
    }

    if (event->eventType != keyEvent)
    {
        return;
    }

    int key = event->key;
    int viewH = getDimensions().getHeight();
    bool handled = true;

    if (key == 2) // Ctrl+B: selectie starten / stoppen
    {
        toggleSelectionAnchor();
    }
    else if (key == 3) // Ctrl+C: kopieren
    {
        copySelection();
    }
    else if (key == 24) // Ctrl+X: knippen
    {
        cutSelection();
    }
    else if (key == 22) // Ctrl+V: plakken
    {
        pasteClipboard();
    }
    else if (key == KEY_SLEFT && cursorCol > 0)
    {
        if (!selecting)
        {
            selecting = true;
            anchorRow = cursorRow;
            anchorCol = cursorCol;
        }
        --cursorCol;
    }
    else if (key == KEY_SRIGHT && cursorCol < static_cast<int>(lines[static_cast<size_t>(cursorRow)].size()))
    {
        if (!selecting)
        {
            selecting = true;
            anchorRow = cursorRow;
            anchorCol = cursorCol;
        }
        ++cursorCol;
    }
    else if (key == kbEsc && selecting)
    {
        clearSelection();
    }
    else if (key == kbUp)
    {
        if (cursorRow > 0)
        {
            --cursorRow;
            int len = static_cast<int>(lines[static_cast<size_t>(cursorRow)].size());
            if (cursorCol > len) cursorCol = len;
        }
    }
    else if (key == kbDown)
    {
        if (cursorRow + 1 < static_cast<int>(lines.size()))
        {
            ++cursorRow;
            int len = static_cast<int>(lines[static_cast<size_t>(cursorRow)].size());
            if (cursorCol > len) cursorCol = len;
        }
    }
    else if (key == kbLeft)
    {
        if (cursorCol > 0)
        {
            --cursorCol;
        }
        else if (cursorRow > 0)
        {
            --cursorRow;
            cursorCol = static_cast<int>(lines[static_cast<size_t>(cursorRow)].size());
        }
    }
    else if (key == kbRight)
    {
        int len = static_cast<int>(lines[static_cast<size_t>(cursorRow)].size());
        if (cursorCol < len)
        {
            ++cursorCol;
        }
        else if (cursorRow + 1 < static_cast<int>(lines.size()))
        {
            ++cursorRow;
            cursorCol = 0;
        }
    }
    else if (key == kbHome)
    {
        cursorCol = 0;
    }
    else if (key == kbEnd)
    {
        cursorCol = static_cast<int>(lines[static_cast<size_t>(cursorRow)].size());
    }
    else if (key == kbPrevPage)
    {
        int step = (viewH > 1) ? (viewH - 1) : 1;
        cursorRow = (cursorRow > step) ? (cursorRow - step) : 0;
        int len = static_cast<int>(lines[static_cast<size_t>(cursorRow)].size());
        if (cursorCol > len) cursorCol = len;
    }
    else if (key == kbNextPage)
    {
        int step = (viewH > 1) ? (viewH - 1) : 1;
        int maxRow = static_cast<int>(lines.size()) - 1;
        cursorRow = (cursorRow + step < maxRow) ? (cursorRow + step) : maxRow;
        int len = static_cast<int>(lines[static_cast<size_t>(cursorRow)].size());
        if (cursorCol > len) cursorCol = len;
    }
    else if (key == kbBackspace || key == kbBS || key == 127)
    {
        handleBackspace();
    }
    else if (key == kbDelete)
    {
        handleDelete();
    }
    else if (key == kbEnter || key == kbReturn || key == kbKeyEnter)
    {
        insertNewLine();
    }
    else if (key == kbTab)
    {
        for (int i = 0; i < 4; ++i)
        {
            insertChar(' ');
        }
    }
    else if (key >= 32 && key <= 126)
    {
        insertChar(static_cast<char>(key));
    }
    else
    {
        handled = false;
    }

    if (handled)
    {
        ensureCursorVisible();
        event->clear();
    }
}
