//-----------------------------------------------------------------------------------
// Program   : OwlValidator.h
//
// Doel      : Input validators for OwlInputLine
//-----------------------------------------------------------------------------------

#if defined(Uses_OwlValidator) && !defined(__OwlValidator)
#define __OwlValidator

#include <string>
#include <regex>
#include <cctype>

namespace owl
{
    class OwlValidator
    {
    public:
        virtual ~OwlValidator() {}

        // Wordt aangeroepen bij elke toetsaanslag (voorkomt ongeldige tekens direct)
        virtual bool isValidInput(const std::string& /*candidate*/, char /*ch*/) const
        {
            return true;
        }

        // Wordt aangeroepen bij validatie van het gehele veld
        virtual bool isValid(const std::string& /*text*/) const
        {
            return true;
        }

        virtual std::string getErrorMessage() const
        {
            return errorMessage;
        }

    protected:
        std::string errorMessage = "Ongeldige invoer";
    };

    // 1. Verplicht veld (mag niet leeg zijn)
    class OwlRequiredValidator : public OwlValidator
    {
    public:
        OwlRequiredValidator(const std::string& msg = "Dit veld is verplicht")
        {
            errorMessage = msg;
        }

        bool isValid(const std::string& text) const override
        {
            for (char c : text)
            {
                if (!std::isspace(static_cast<unsigned char>(c)))
                {
                    return true;
                }
            }
            return false;
        }
    };

    // 2. Geheel getal binnen een bereik (bijv. 0..999)
    class OwlRangeValidator : public OwlValidator
    {
    public:
        OwlRangeValidator(long minVal, long maxVal)
            : minVal(minVal), maxVal(maxVal)
        {
            errorMessage = "Waarde moet tussen " + std::to_string(minVal) +
                " en " + std::to_string(maxVal) + " liggen";
        }

        bool isValidInput(const std::string& candidate, char ch) const override
        {
            if (std::isdigit(static_cast<unsigned char>(ch)))
            {
                return true;
            }
            // Minteken alleen toegestaan op positie 0 als minVal < 0
            if (ch == '-' && minVal < 0 && candidate.size() >= 1 && candidate[0] == '-')
            {
                return candidate.find('-', 1) == std::string::npos;
            }
            return false;
        }

        bool isValid(const std::string& text) const override
        {
            if (text.empty() || text == "-")
            {
                return false;
            }
            try
            {
                size_t idx = 0;
                long val = std::stol(text, &idx);
                return (idx == text.size()) && (val >= minVal && val <= maxVal);
            }
            catch (...)
            {
                return false;
            }
        }

    private:
        long minVal;
        long maxVal;
    };

    // 3. Reguliere expressie (bijv. postcode, e-mail, datum)
    class OwlRegexValidator : public OwlValidator
    {
    public:
        OwlRegexValidator(const std::string& pattern, const std::string& msg = "Ongeldig formaat")
            : pattern(pattern)
        {
            errorMessage = msg;
        }

        bool isValid(const std::string& text) const override
        {
            return std::regex_match(text, pattern);
        }

    private:
        std::regex pattern;
    };
}

#endif
