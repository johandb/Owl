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
#include <functional>
#include <algorithm>

namespace owl
{
    enum class InputMode
    {
        Normal,
        Password,
        Numeric,         // Alleen cijfers (0-9), handig voor ID's, leeftijden, aantallen
        NumericPassword, // Alleen cijfers, gemaskeerd (bijv. pincode)
        Decimal          // Cijfers, optioneel minteken vooraan en één decimaalteken (. of ,)
    };

    class OwlValidator;

    class OwlInputLine : public OwlWindow
    {
    public:
        using EnterCallback = std::function<void()>;

        OwlInputLine(int x, int y, int width, int maxLen = 64, InputMode mode = InputMode::Normal, char maskChar = '*');
        virtual ~OwlInputLine();

        virtual void paint();
        virtual void handleEvent(OwlEvent* event);

        void setData(const std::string& text);
        std::string getData() const;
        int getInt(int defaultValue = 0) const;
        double getDouble(double defaultValue = 0.0) const;

        virtual size_t dataSize() const override;
        virtual size_t dataAlign() const override;
        virtual void getRecord(void* rec) override;
        virtual void setRecord(const void* rec) override;

        void setMode(InputMode newMode);
        InputMode getMode() const { return mode; }
        void setMaskChar(char ch);

        void setOnEnter(EnterCallback callback);

        // Specifieke overload voor methodes ZONDER parameters (lost overload-ambiguïteit op, zoals bij select())
        // Specifieke overload voor methodes ZONDER parameters (inclusief basisklasse-methodes zoals OwlWindow::select)
        template <typename Target, typename Owner, typename R>
        void setOnEnter(Target* target, R(Owner::* method)())
        {
            if (target != nullptr && method != nullptr)
            {
                onEnter = [target, method]() { (target->*method)(); };
            } else
            {
                onEnter = nullptr;
            }
        }

        template <typename Target, typename Owner, typename R>
        void setOnEnter(const Target* target, R(Owner::* method)() const)
        {
            if (target != nullptr && method != nullptr)
            {
                onEnter = [target, method]() { (target->*method)(); };
            } else
            {
                onEnter = nullptr;
            }
        }

        template <typename Target, typename Owner, typename R, typename... Params, typename... CallArgs>
        void setOnEnter(Target* target, R(Owner::* method)(Params...), CallArgs&&... args)
        {
            if (target != nullptr && method != nullptr)
            {
                onEnter = [target, method, args...]() { (target->*method)(args...); };
            } else
            {
                onEnter = nullptr;
            }
        }

        template <typename Target, typename Owner, typename R, typename... Params, typename... CallArgs>
        void setOnEnter(const Target* target, R(Owner::* method)(Params...) const, CallArgs&&... args)
        {
            if (target != nullptr && method != nullptr)
            {
                onEnter = [target, method, args...]() { (target->*method)(args...); };
            } else
            {
                onEnter = nullptr;
            }
        }

        void setValidator(OwlValidator* val, bool takeOwnership = true);
        OwlValidator* getValidator() const { return validator; }
        bool validate(bool showMessage = true) const;

    private:
        std::string data;
        int maxLen;
        int curPos;     // Positie van de cursor in de tekst
        int firstPos;   // Eerste zichtbare teken (bij horizontaal scrollen)

        InputMode mode;
        char maskChar;
        
        EnterCallback onEnter = nullptr;
        OwlValidator* validator = nullptr;
        bool ownsValidator = false;
        bool isValidNumericChar(char ch) const;
    };

}

#endif
