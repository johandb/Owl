//-----------------------------------------------------------------------------------
// Program   : OwlActionLabel.h
//
// Doel      : Interface for the OwlActionLabel class (klikbaar / sneltoets label)
//
// Author    : Johan den Boer
//-----------------------------------------------------------------------------------

#if defined(Uses_OwlActionLabel) && !defined(__OwlActionLabel)
#define __OwlActionLabel

#include <OwlLabel.h>
#include <functional>

namespace owl
{

    class OwlActionLabel : public OwlLabel
    {
    public:
        using ActionCallback = std::function<void()>;

        // 1. Constructor met command ID
        OwlActionLabel(int x, int y, const std::string& text, int command, ActionCallback callback = nullptr, int hotKey = 0);

        // 2. Constructor met directe lambda/functie
        OwlActionLabel(int x, int y, const std::string& text, ActionCallback callback, int hotKey = 0);

        // 3. Template constructor voor member-functies (met optionele explicit hotKey zoals kbF6)
        template <typename T>
        OwlActionLabel(int x, int y, const std::string& text, T* instance, void (T::* memberFn)(), int hotKey = 0)
            : OwlLabel(x, y, text, nullptr), command(0), callback([instance, memberFn]() { (instance->*memberFn)(); })
        {
            setState(sfSelectable, false);
            setState(sfVisible, true);
            this->hotKey = (hotKey != 0) ? hotKey : extractHotKey(text);
        }

        virtual ~OwlActionLabel() = default;

        virtual void handleEvent(OwlEvent* event) override;

        void setHotKey(int key) { hotKey = key; }
        int getHotKey() const { return hotKey; }

        void setCommand(int cmd);
        int getCommand() const;
        void setCallback(ActionCallback cb);

    protected:
        void triggerAction();
        int extractHotKey(const std::string& text) const;

    private:
        int command;
        int hotKey; // int i.p.v. char zodat ook functietoetsen (KEY_F(6) / kbF6) passen
        ActionCallback callback;
    };

}

#endif
