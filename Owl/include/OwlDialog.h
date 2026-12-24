//-----------------------------------------------------------------------------------
// Program   : OwlDialog.h
//
// Doel      : Interface for the OwlDialog class
//
// Author    : Johan den Boer
//-----------------------------------------------------------------------------------

#if defined(Uses_OwlDialog) && !defined(__OwlDialog)
#define __OwlDialog

#include <string>

namespace owl
{

    class OwlDialog : public OwlFrameWindow
    {
    public:
        OwlDialog(int x, int y, int h, int w, const std::string& title);
        OwlDialog(int h, int w, const std::string& title); // Centreert automatisch op desktop
        virtual ~OwlDialog();

        virtual void handleEvent(OwlEvent* event) override;
        virtual bool valid(int command);
    };

    int execDialog(OwlDialog* dialog, void* data = nullptr, bool autoDelete = true);

}

#endif
