//--------------------------------------------------------------------
// File       : OwlLine.h
//
// Purpose    : Interface for the OwlLine class (horizontal divider)
//
// Author     : Johan den Boer
//--------------------------------------------------------------------
#if defined(Uses_OwlLine) && !defined(__OwlLine)
#define __OwlLine

#include <OwlWindow.h>
#include <OwlDisplay.h>

namespace owl
{

    class OwlLine : public OwlWindow
    {
    public:
        // Door '= owlSingleHL' (of '= 0x2500') werkt de aanroep met 3 argumenten: OwlLine(x, y, w)
        OwlLine(int x, int y, int w, attr_t lineChar = owlSingleHL);
        OwlLine(OwlDimension dim, attr_t lineChar = owlSingleHL);
        virtual ~OwlLine() = default;

        virtual void paint() override;

        void setLineChar(attr_t ch);
        attr_t getLineChar() const;

    private:
        attr_t lineChar;
    };

}

#endif