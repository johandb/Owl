//-----------------------------------------------------------------------------------
// Program   : OwlRadioButtonGroup.h
//
// Doel      : Interface for the OwlRadioButtonGroup class
//
// Author    : Johan den Boer
//-----------------------------------------------------------------------------------

#if defined(Uses_OwlRadioButtonGroup) && !defined(__OwlRadioButtonGroup)
#define __OwlRadioButtonGroup

#include <string>
#include <vector>

namespace owl
{

    class OwlRadioButtonGroup : public OwlWindow
    {
    public:
        OwlRadioButtonGroup(int x, int y, int width,
            const std::vector<std::string>& options,
            int initialIndex = 0);
        virtual ~OwlRadioButtonGroup();

        virtual void paint() override;
        virtual void handleEvent(OwlEvent* event) override;

        int getSelectedIndex() const;
        void setSelectedIndex(int index);
        std::string getSelectedOption() const;

        virtual size_t dataSize() const override;
        virtual size_t dataAlign() const override;
        virtual void getRecord(void* rec) override;
        virtual void setRecord(const void* rec) override;

    private:
        std::vector<std::string> options;
        int selectedIndex;
    };

}

#endif
