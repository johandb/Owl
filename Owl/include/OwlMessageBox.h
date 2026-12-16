#if defined(Uses_OwlMessageBox) && !defined(__OwlMessageBox)
#define __OwlMessageBox

#include <string>

namespace owl
{

    const int cmOK = 10;
    const int cmCancel = 11;

    class OwlMessageBox : public OwlFrameWindow
    {
    public:
        OwlMessageBox(const std::string& title, const std::string& message);
        virtual ~OwlMessageBox();

        virtual void paint();
        virtual void handleEvent(OwlEvent* event);

    private:
        std::string message;
    };

    // Handige helper-functie (net zoals in Turbo Vision)
    int messageBox(const std::string& title, const std::string& message);

}

#endif
