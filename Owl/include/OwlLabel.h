#pragma once
//-----------------------------------------------------------------------------------
// Program   : OwlLabel.h
//
// Doel      : Interface for the OwlLabel class
//
// Author    : Johan den Boer
//-----------------------------------------------------------------------------------

#if defined(Uses_OwlLabel) && !defined(__OwlLabel)
#define __OwlLabel

#include <string>

namespace owl
{

    class OwlLabel : public OwlWindow
    {
    public:
        OwlLabel(int x, int y, const std::string& text, OwlWindow* link = nullptr);
        virtual ~OwlLabel();

        virtual void paint();
        virtual void handleEvent(OwlEvent* event) override;

        void setText(const std::string& text);
        std::string getText() const;

    private:
        std::string text;
        OwlWindow* link; // Optioneel: gekoppelde control (bijv. een OwlInputLine) voor sneltoets (~N~aam:)
    };

}

#endif
