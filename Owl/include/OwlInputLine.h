//-----------------------------------------------------------------------------------
// Program   : OwlInputLine.h
//
// Doel      : Interface for the OwlInputLine class
//
// Author    : Johan den Boer
//-----------------------------------------------------------------------------------

#if defined(Uses_OwlInputLine) && !defined(__OwlInputLine)
#define __OwlInputLine

#include <string>

namespace owl
{
    class OwlValidator;

    class OwlInputLine : public OwlWindow
    {
    public:
        OwlInputLine(int x, int y, int width, int maxLen = 64);
        virtual ~OwlInputLine();

        virtual void paint();
        virtual void handleEvent(OwlEvent* event);

        void setData(const std::string& text);
        std::string getData() const;

        virtual size_t dataSize() const override;
        virtual size_t dataAlign() const override;
        virtual void getRecord(void* rec) override;
        virtual void setRecord(const void* rec) override;

        void setValidator(OwlValidator* val, bool takeOwnership = true);
        OwlValidator* getValidator() const { return validator; }
        bool validate(bool showMessage = true) const;

    private:
        std::string data;
        int maxLen;
        int curPos;     // Positie van de cursor in de tekst
        int firstPos;   // Eerste zichtbare teken (bij horizontaal scrollen)
        
        OwlValidator* validator = nullptr;
        bool ownsValidator = false;
    };

}

#endif
