//-----------------------------------------------------------------------------------
// Program   : OwlButton.h
//
// Doel      : Interface for the OwlButton class
//
// Author    : Johan den Boer
//-----------------------------------------------------------------------------------

#if defined(Uses_OwlButton) && !defined(__OwlButton)
#define __OwlButton

#include <functional>
#include <string>

namespace owl
{

    class OwlButton : public OwlWindow
    {
    public:
        using ActionCallback = std::function<void()>;

        OwlButton(int x, int y, int width, const std::string& title, int command, bool isDefault = false);
        OwlButton(int x, int y, int width, const std::string& title, ActionCallback action, bool isDefault = false);

        template <typename T, typename R, typename... Params, typename... CallArgs>
        OwlButton(int x, int y, int width, const std::string& title,
            T* target, R(T::* method)(Params...), CallArgs&&... args)
            : OwlButton(x, y, width, title, false, target, method, args...)
        {
        }

        template <typename T, typename R, typename... Params, typename... CallArgs>
        OwlButton(int x, int y, int width, const std::string& title,
            const T* target, R(T::* method)(Params...) const, CallArgs&&... args)
            : OwlButton(x, y, width, title, false, target, method, args...)
        {
        }

        template <typename T, typename R, typename... Params, typename... CallArgs>
        OwlButton(int x, int y, int width, const std::string& title, bool isDefault,
            T* target, R(T::* method)(Params...), CallArgs&&... args)
            : OwlWindow(x, y, 1, width, title),
            command(0),
            defaultBtn(isDefault),
            action((target != nullptr && method != nullptr)
                ? ActionCallback([target, method, args...]() { (target->*method)(args...); })
                : ActionCallback(nullptr))
        {
            setState(sfSelectable, true);
            setState(sfTopLevel, false);
            if (isDefault)
            {
                setState(sfDefault, true);
            }
            setColor(cMenu);
        }

        template <typename T, typename R, typename... Params, typename... CallArgs>
        OwlButton(int x, int y, int width, const std::string& title, bool isDefault,
            const T* target, R(T::* method)(Params...) const, CallArgs&&... args)
            : OwlWindow(x, y, 1, width, title),
            command(0),
            defaultBtn(isDefault),
            action((target != nullptr && method != nullptr)
                ? ActionCallback([target, method, args...]() { (target->*method)(args...); })
                : ActionCallback(nullptr))
        {
            setState(sfSelectable, true);
            setState(sfTopLevel, false);
            if (isDefault)
            {
                setState(sfDefault, true);
            }
            setColor(cMenu);
        }

        virtual ~OwlButton();

        int getCommand() const;
        bool isDefaultButton() const;
        bool hasAction() const;
        void executeAction();

        virtual void paint() override;
        virtual void handleEvent(OwlEvent* event) override;

    private:
        int command;
        bool defaultBtn;
        ActionCallback action;
    };

}

#endif
