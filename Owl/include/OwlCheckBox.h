//-----------------------------------------------------------------------------------
// Program   : OwlCheckBox.h
//
// Doel      : Interface for the OwlCheckBox class
//
// Author    : Johan den Boer
//-----------------------------------------------------------------------------------

#if defined(Uses_OwlCheckBox) && !defined(__OwlCheckBox)
#define __OwlCheckBox

#include <string>

namespace owl
{

    class OwlCheckBox : public OwlWindow
    {
    public:
        OwlCheckBox(int x, int y, const std::string& label, bool initialState = false);
        virtual ~OwlCheckBox();

        virtual void paint() override;
        virtual void handleEvent(OwlEvent* event) override;

        bool isChecked() const;
        void setChecked(bool state);
        void toggle();

        virtual size_t dataSize() const override;
        virtual size_t dataAlign() const override;
        virtual void getRecord(void* rec) override;
        virtual void setRecord(const void* rec) override;

    private:
        char getHotKey() const;

        std::string label;
        bool checked;
    };

}

#endif
