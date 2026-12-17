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
    const int cmOK = 10;
    const int cmCancel = 11;

    enum EventType { noEvent, keyEvent, commandEvent };

    class OwlEvent
    {
    public:
        OwlEvent() : eventType(noEvent), key(0), command(0) {}

        void clear()
        {
            eventType = noEvent;
            key = 0;
            command = 0;
        }

        EventType eventType;
        int key;
        int command; // Toegevoegd voor menu-commando's
    };

}
#endif
