//-----------------------------------------------------------------------------------
// Program   : OwlEvent.h
//
// Doel      : Interface for the OwlEvent class
//
// Author    : Johan den Boer
//
// Created on : 16 februari 2016, 20:27
//-----------------------------------------------------------------------------------

//-----------------------------------------------------------------------------------
#if defined(Uses_OwlEvent) && !defined( __OwlEvent)
#define __OwlEvent

namespace owl
{
    class OwlWindow;

    enum EventType { noEvent, keyEvent, commandEvent, mouseEvent };
    enum MouseAction { mouseNone, mouseDown, mouseMove, mouseUp };

    struct OwlEvent
    {
        int eventType = noEvent;
        int key = 0;
        int command = 0;
        int mouseX = 0;
        int mouseY = 0;
        int mouseAction = mouseNone;
        OwlWindow* target = nullptr;

        void clear()
        {
            eventType = noEvent;
            key = 0;
            command = 0;
            mouseX = 0;
            mouseY = 0;
            target = nullptr;
        }
    };
}

#endif
