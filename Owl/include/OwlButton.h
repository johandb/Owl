//-----------------------------------------------------------------------------------
// Program   : OwlButton.h
//
// Doel      : Interface for the OwlButton class
//
// Author    : Johan den Boer
//-----------------------------------------------------------------------------------

#if defined(Uses_OwlButton) && !defined(__OwlButton)
#define __OwlButton

#include <string>

namespace owl
{

    class OwlButton : public OwlWindow
    {
    public:
        OwlButton(int x, int y, int width, const std::string& title, int command, bool isDefault = false);
        virtual ~OwlButton();

        virtual void paint();
        virtual void handleEvent(OwlEvent* event);

        int getCommand() const;
        bool isDefaultButton() const;

    private:
        int command;
        bool defaultBtn;
    };

}

#endif
