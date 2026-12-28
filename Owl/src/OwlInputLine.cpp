//-----------------------------------------------------------------------------------
// Program    : OwlInputLine.cpp
//
// Doel       : Implementation for OwlInputLine class
//
// Author     : Johan den Boer
//-----------------------------------------------------------------------------------

#define Uses_OwlInputLine
#define Uses_OwlValidator
#define Uses_OwlMessageBox
#define Uses_OwlWindow
#define Uses_OwlDisplay
#define Uses_OwlEvent
#define Uses_OwlKey
#define Uses_OwlColorPalette

#include <Owl.h>
#include <cctype>

using namespace owl;

//-----------------------------------------------------------------------------------
OwlInputLine::OwlInputLine(int x, int y, int width, int maxLen, InputMode mode, char maskChar)
    : OwlWindow(x, y, 1, width, ""), maxLen(maxLen), curPos(0), firstPos(0), mode(mode), maskChar(maskChar)
{
    setState(sfSelectable, true);
    setState(sfTopLevel, false);
    setColor(cField);
}

//-----------------------------------------------------------------------------------
OwlInputLine::~OwlInputLine()
{
    if (ownsValidator && validator != nullptr)
    {
        delete validator;
        validator = nullptr;
    }
}

//-----------------------------------------------------------------------------------
void OwlInputLine::setValidator(OwlValidator* val, bool takeOwnership)
{
    if (ownsValidator && validator != nullptr)
    {
        delete validator;
    }
    validator = val;
    ownsValidator = takeOwnership;
}

//-----------------------------------------------------------------------------------
void OwlInputLine::setMode(InputMode newMode)
{
    mode = newMode;
    paint(); // Of jouw methode om te hertekenen
}

//-----------------------------------------------------------------------------------
void OwlInputLine::setMaskChar(char ch)
{
    maskChar = ch;
    paint();
}

//-----------------------------------------------------------------------------------
int OwlInputLine::getInt(int defaultValue) const
{
    if (data.empty() || data == "-")
    {
        return defaultValue;
    }
    try
    {
        return std::stoi(data);
    }
    catch (...)
    {
        return defaultValue;
    }
}

//-----------------------------------------------------------------------------------
double OwlInputLine::getDouble(double defaultValue) const
{
    if (data.empty() || data == "-" || data == "." || data == ",")
    {
        return defaultValue;
    }
    try
    {
        std::string normalized = data;
        std::replace(normalized.begin(), normalized.end(), ',', '.');
        return std::stod(normalized);
    }
    catch (...)
    {
        return defaultValue;
    }
}

//-----------------------------------------------------------------------------------
void OwlInputLine::setOnEnter(EnterCallback callback)
{
    onEnter = callback;
}


//-----------------------------------------------------------------------------------
bool OwlInputLine::isValidNumericChar(char ch) const
{
    if (std::isdigit(static_cast<unsigned char>(ch)))
    {
        return true;
    }

    if (mode == InputMode::Decimal)
    {
        // Minteken mag alleen helemaal vooraan (positie 0) en als er nog geen minteken staat
        if (ch == '-')
        {
            return (curPos == 0 && data.find('-') == std::string::npos);
        }

        // Punt of komma mag maar één keer voorkomen (en niet vóór een bestaand minteken)
        if (ch == '.' || ch == ',')
        {
            bool hasSeparator = (data.find('.') != std::string::npos || data.find(',') != std::string::npos);
            bool beforeMinus = (!data.empty() && data[0] == '-' && curPos == 0);
            return (!hasSeparator && !beforeMinus);
        }
    }

    return false;
}

//-----------------------------------------------------------------------------------
bool OwlInputLine::validate(bool showMessage) const
{
    if (validator == nullptr)
    {
        return true;
    }

    if (!validator->isValid(data))
    {
        if (showMessage)
        {
            messageBox("Validatiefout", validator->getErrorMessage(), msgError);
        }
        return false;
    }
    return true;
}

//-----------------------------------------------------------------------------------
//-----------------------------------------------------------------------------------
void OwlInputLine::paint()
{
    OwlRect bounds = getClippedBounds();
    if (bounds.isEmpty())
    {
        return;
    }

    OwlDisplay b;
    int w = bounds.width;

    // Zorg dat de cursor altijd binnen het zichtbare (geclipte) venster blijft
    if (curPos < firstPos)
    {
        firstPos = curPos;
    } else if (curPos >= firstPos + w)
    {
        firstPos = curPos - w + 1;
    }

    // Groen (cItemsel) als het veld focus heeft, anders wit (cField)
    bool isFocused = getState(sfSelected);
    attr_t normalFieldAttr = mapColor(palField, getColor());
    attr_t fieldAttr = isFocused ? mapColor(palFieldSelected, cItemsel) : normalFieldAttr;

    // Vul eerst het hele zichtbare veld met spaties
    b.moveChar(kbSpace, 0, w, fieldAttr);

    // Bepaal of de tekst gemaskeerd moet worden (bijv. met '*')
    bool isPassword = (mode == InputMode::Password || mode == InputMode::NumericPassword);
    std::string displayData = isPassword ? std::string(data.length(), maskChar) : data;

    // Teken het zichtbare deel van de tekst
    if (firstPos < static_cast<int>(displayData.length()))
    {
        std::string visibleText = displayData.substr(firstPos, static_cast<size_t>(w));
        b.moveStr(visibleText, 0, fieldAttr);
    }

    // Teken een zichtbaar cursor-blokje op de huidige cursorpositie als het veld focus heeft
    if (isFocused)
    {
        int cursorScreenOffset = curPos - firstPos;
        if (cursorScreenOffset >= 0 && cursorScreenOffset < w)
        {
            char charUnderCursor = (curPos < static_cast<int>(displayData.length())) ? displayData[curPos] : ' ';
            b.moveChar(charUnderCursor, cursorScreenOffset, 1, normalFieldAttr | aReverse);
        }
    }

    b.writeLine(bounds.screenY, bounds.screenX, w, 1);
}

//-----------------------------------------------------------------------------------
//-----------------------------------------------------------------------------------
void OwlInputLine::handleEvent(OwlEvent* event)
{
    if (event->eventType == mouseEvent)
    {
        if (containsPoint(event->mouseX, event->mouseY))
        {
            OwlRect bounds = getClippedBounds();
            select();

            int clickedPos = firstPos + bounds.offsetX + (event->mouseX - bounds.screenX);
            int dataLen = static_cast<int>(data.length());
            if (clickedPos < 0)
            {
                clickedPos = 0;
            } else if (clickedPos > dataLen)
            {
                clickedPos = dataLen;
            }
            curPos = clickedPos;

            event->clear();
        }
        return;
    }

    if (event->eventType != keyEvent || !getState(sfSelected))
    {
        return;
    }

    switch (event->key)
    {
    case kbLeft:
        if (curPos > 0)
        {
            curPos--;
        }
        event->clear();
        break;

    case kbRight:
        if (curPos < static_cast<int>(data.length()))
        {
            curPos++;
        }
        event->clear();
        break;

    case kbHome:
        curPos = 0;
        event->clear();
        break;

    case kbEnd:
        curPos = static_cast<int>(data.length());
        event->clear();
        break;

    case kbBackspace:
    case kbBS:
        if (curPos > 0)
        {
            data.erase(curPos - 1, 1);
            curPos--;
        }
        event->clear();
        break;

    case kbDelete:
        if (curPos < static_cast<int>(data.length()))
        {
            data.erase(curPos, 1);
        }
        event->clear();
        break;

    case kbEnter:
    case kbReturn:
    case KEY_ENTER:
        if (onEnter != nullptr)
        {
            event->clear();
            onEnter();
        }
        break;

    default:
        // Printbare ASCII-tekens invoegen
        if (event->key >= 32 && event->key <= 126)
        {
            char ch = static_cast<char>(event->key);

            bool isNumericMode = (mode == InputMode::Numeric ||
                mode == InputMode::NumericPassword ||
                mode == InputMode::Decimal);

            if (isNumericMode && !isValidNumericChar(ch))
            {
                event->clear();
                break;
            }

            if (static_cast<int>(data.length()) < maxLen)
            {
                std::string candidate = data;
                candidate.insert(curPos, 1, ch);

                if (validator == nullptr || validator->isValidInput(candidate, ch))
                {
                    data = candidate;
                    curPos++;
                }
            }
            event->clear();
        }
        break;
    }
}

//-----------------------------------------------------------------------------------
std::string OwlInputLine::getData() const
{
    return data;
}

//-----------------------------------------------------------------------------------
void OwlInputLine::setData(const std::string& text)
{
    data = text.substr(0, static_cast<size_t>(maxLen));
    curPos = static_cast<int>(data.length());
    firstPos = 0;
}

//-----------------------------------------------------------------------------------
size_t OwlInputLine::dataSize() const
{
    return sizeof(std::string);
}

//-----------------------------------------------------------------------------------
void OwlInputLine::getRecord(void* rec)
{
    if (rec != nullptr)
    {
        *static_cast<std::string*>(rec) = data;
    }
}

//-----------------------------------------------------------------------------------
void OwlInputLine::setRecord(const void* rec)
{
    if (rec != nullptr)
    {
        setData(*static_cast<const std::string*>(rec));
    }
}

//-----------------------------------------------------------------------------------
size_t OwlInputLine::dataAlign() const
{
    return alignof(std::string);
}

