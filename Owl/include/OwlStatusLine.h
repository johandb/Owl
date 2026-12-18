//-----------------------------------------------------------------------------------
// Program   : OwlStatusLine.h
//
// Doel      : Interface for the OwlStatusLine class
//
// Author    : Johan den Boer
//-----------------------------------------------------------------------------------

#if defined(Uses_OwlStatusLine) && !defined(__OwlStatusLine)
#define __OwlStatusLine

#include <functional>
#include <string>
#include <vector>

namespace owl
{

    class OwlStatusItem
    {
    public:
        using ActionCallback = std::function<void()>;

        OwlStatusItem(const std::string& label, int key, int command);
        OwlStatusItem(const std::string& label, int key, ActionCallback action);

        template <typename T, typename R, typename... Params, typename... CallArgs>
        OwlStatusItem(const std::string& label, int key,
            T* target, R(T::* method)(Params...), CallArgs&&... args)
            : label(label),
            key(key),
            command(0),
            action((target != nullptr && method != nullptr)
                ? ActionCallback([target, method, args...]() { (target->*method)(args...); })
                : ActionCallback(nullptr))
        {
        }

        template <typename T, typename R, typename... Params, typename... CallArgs>
        OwlStatusItem(const std::string& label, int key,
            const T* target, R(T::* method)(Params...) const, CallArgs&&... args)
            : label(label),
            key(key),
            command(0),
            action((target != nullptr && method != nullptr)
                ? ActionCallback([target, method, args...]() { (target->*method)(args...); })
                : ActionCallback(nullptr))
        {
        }

        const std::string& getLabel() const;
        int getKey() const;
        int getCommand() const;
        bool hasAction() const;
        void executeAction() const;

    private:
        std::string label;
        int key;
        int command;
        ActionCallback action;
    };

    class OwlStatusLine : public OwlWindow
    {
    public:
        OwlStatusLine(int y, int width, const std::vector<OwlStatusItem>& items = {});
        virtual ~OwlStatusLine();

        void setItems(const std::vector<OwlStatusItem>& newItems);
        void addItem(const OwlStatusItem& item);
        void setStatusText(const std::string& text);

        virtual void paint() override;
        virtual void handleEvent(OwlEvent* event) override;

    private:
        std::vector<OwlStatusItem> items;
        std::string statusText;
    };

}

#endif
