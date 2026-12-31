//-----------------------------------------------------------------------------------
// Program   : OwlMessageBox.h
//
// Doel      : Interface for the OwlMessageBox class
//
// Author    : Johan den Boer
//-----------------------------------------------------------------------------------

#if defined(Uses_OwlMessageBox) && !defined(__OwlMessageBox)
#define __OwlMessageBox

#include <string>

namespace owl
{
    enum OwlMessageMode
    {
        msgInfo,
        msgWarning,
        msgError,
        msgConfirm
    };

    class OwlMessageBox : public OwlFrameWindow
    {
    public:
        OwlMessageBox(const std::string& title, const std::string& message, OwlMessageMode mode = msgInfo);
        virtual ~OwlMessageBox();

        virtual void paint();
        virtual void handleEvent(OwlEvent* event);

    private:
        std::string message;
        OwlMessageMode mode;
        int selectedBtn = 0; // 0 = OK, 1 = Cancel
    };

    int messageBox(const std::string& title, const std::string& message, OwlMessageMode mode = msgInfo);
}

#endif
