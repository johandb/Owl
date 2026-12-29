//-----------------------------------------------------------------------------------
// Program   : OwlActionLabel.cpp
//
// Doel      : Implementation for the OwlActionLabel class
//
// Author    : Johan den Boer
//-----------------------------------------------------------------------------------

#define Uses_OwlActionLabel
#define Uses_OwlLabel
#define Uses_OwlEvent
#define Uses_OwlDisplay
#define Uses_OwlKey

#include <Owl.h>
#include <cctype>

using namespace owl;

//-----------------------------------------------------------------------------------
OwlActionLabel::OwlActionLabel(int x, int y, const std::string& text, int command, ActionCallback callback, int key)
    : OwlLabel(x, y, text, nullptr), command(command), callback(callback)
{
    setState(sfVisible, true);
    setState(sfSelectable, false);
    hotKey = (key != 0) ? key : extractHotKey(text);
}

//-----------------------------------------------------------------------------------
OwlActionLabel::OwlActionLabel(int x, int y, const std::string& text, ActionCallback callback, int key)
    : OwlLabel(x, y, text, nullptr), command(0), callback(callback)
{
    setState(sfVisible, true);
    setState(sfSelectable, false);
    hotKey = (key != 0) ? key : extractHotKey(text);
}

//-----------------------------------------------------------------------------------
int OwlActionLabel::extractHotKey(const std::string& text) const
{
    // 1. Automatische herkenning van "F1" t/m "F12" (bijv. "F6) Add" of "~F6~ Add")
    std::string clean = text;
    clean.erase(std::remove(clean.begin(), clean.end(), kbTilde), clean.end());

    if (clean.size() >= 2 && (clean[0] == 'F' || clean[0] == 'f') && std::isdigit(static_cast<unsigned char>(clean[1])))
    {
        int fNum = clean[1] - '0';
        if (clean.size() >= 3 && std::isdigit(static_cast<unsigned char>(clean[2])))
        {
            fNum = fNum * 10 + (clean[2] - '0');
        }
        if (fNum >= 1 && fNum <= 12)
        {
            return KEY_F(fNum);
        }
    }

    // 2. Zoek naar '~' (kbTilde) of '&' (KEY_HOT) -> bijv. "~A~dd" wordt kbAlt('a')
    size_t pos = text.find(kbTilde);
    if (pos == std::string::npos)
    {
        pos = text.find(KEY_HOT);
    }
    if (pos != std::string::npos && pos + 1 < text.length())
    {
        return kbAlt(text[pos + 1]);
    }

    return 0;
}

//-----------------------------------------------------------------------------------
void OwlActionLabel::handleEvent(OwlEvent* event)
{
    if (event == nullptr || getState(sfDisabled))
    {
        return;
    }

    // 1. Muisklik op het label
    if (event->eventType == mouseEvent && event->mouseAction == mouseDown)
    {
        if (containsPoint(event->mouseX, event->mouseY))
        {
            triggerAction();
            event->clear();
            return;
        }
    }

    // 2. Sneltoets afhandeling (werkt nu voor kbF1..kbF12 én kbAlt('a')..kbAlt('z'))
    if (event->eventType == keyEvent && hotKey != 0)
    {
        int pressed = event->key;
        if (pressed >= kbAltBase + 'A' && pressed <= kbAltBase + 'Z')
        {
            pressed = kbAlt(static_cast<char>(pressed - kbAltBase));
        }

        if (pressed == hotKey)
        {
            triggerAction();
            event->clear();
            return;
        }
    }

    OwlLabel::handleEvent(event);
}

//-----------------------------------------------------------------------------------
void OwlActionLabel::triggerAction()
{
    if (callback)
    {
        callback();
    }

    if (command != 0)
    {
        OwlEvent cmdEvent;
        cmdEvent.eventType = commandEvent;
        cmdEvent.command = command;
        cmdEvent.target = this;

        if (getParent() != nullptr)
        {
            getParent()->handleEvent(&cmdEvent);
        }
    }
}

//-----------------------------------------------------------------------------------
void OwlActionLabel::setCommand(int cmd)
{
    command = cmd;
}

//-----------------------------------------------------------------------------------
int OwlActionLabel::getCommand() const
{
    return command;
}

//-----------------------------------------------------------------------------------
void OwlActionLabel::setCallback(ActionCallback cb)
{
    callback = cb;
}
