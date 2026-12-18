#if defined(Uses_OwlMessageBox) && !defined(__OwlMessageBox)
#define __OwlMessageBox

#include <string>

namespace owl
{

    enum OwlMessageMode
    {
        msgInfo,
        msgWarning,
        msgError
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
    };

    // Handige helper-functie (net zoals in Turbo Vision)
    int messageBox(const std::string& title, const std::string& message, OwlMessageMode mode = msgInfo);


}

#endif
