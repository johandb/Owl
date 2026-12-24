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

#include <Owl.h>

using namespace owl;

//-----------------------------------------------------------------------------------
OwlInputLine::OwlInputLine(int x, int y, int width, int maxLen)
    : OwlWindow(x, y, 1, width, ""), maxLen(maxLen), curPos(0), firstPos(0)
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
    attr_t fieldAttr = isFocused ? cItemsel : getColor();

    // Vul eerst het hele zichtbare veld met spaties
    b.moveChar(kbSpace, 0, w, fieldAttr);

    // Teken het zichtbare deel van de tekst
    if (firstPos < static_cast<int>(data.length()))
    {
        std::string visibleText = data.substr(firstPos, static_cast<size_t>(w));
        b.moveStr(visibleText, 0, fieldAttr);
    }

    // Teken een zichtbaar cursor-blokje op de huidige cursorpositie als het veld focus heeft
    if (isFocused)
    {
        int cursorScreenOffset = curPos - firstPos;
        if (cursorScreenOffset >= 0 && cursorScreenOffset < w)
        {
            char charUnderCursor = (curPos < static_cast<int>(data.length())) ? data[curPos] : ' ';
            b.moveChar(charUnderCursor, cursorScreenOffset, 1, cField | aReverse);
        }
    }

    b.writeLine(bounds.screenY, bounds.screenX, w, 1);
}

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

    default:
        // Printbare ASCII-tekens invoegen
        if (event->key >= 32 && event->key <= 126)
        {
            if (static_cast<int>(data.length()) < maxLen)
            {
                char ch = static_cast<char>(event->key);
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

