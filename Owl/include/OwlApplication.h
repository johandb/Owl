//-----------------------------------------------------------------------------------
// Program   : OwlApplication.h
//
// Doel      : Interface for the OwlApplication class
//
// Author    : Johan den Boer
//
// Created on : 20 mei 2009, 20:27
//-----------------------------------------------------------------------------------

//-----------------------------------------------------------------------------------
#if defined(Uses_OwlApplication) && !defined( __OwlApplication)
#define __OwlApplication

#include <functional>
#include <deque>

//-----------------------------------------------------------------------------------
namespace owl
{
    class OwlDialog;

    //-------------------------------------------------------------------------------
    class OwlApplication
    {
    public:
        OwlApplication(OwlEnvironment* env);
        virtual ~OwlApplication();

        static OwlApplication* getInstance();
        OwlDesktop* getDesktop();

        int run();

        virtual OwlMenubar* initMenubar();
        virtual OwlStatusLine* initStatusLine();
        virtual void handleEvent(OwlEvent* event);
        void getEvent(OwlEvent* event);
        void putEvent(const OwlEvent& event);
        void putCommand(int command, OwlWindow* target = nullptr);
        void removeEventsForTarget(const OwlWindow* target);

        OwlEnvironment* getEnvironment() const;

        int execDialog(OwlDialog* dlg, void* rec = nullptr, std::function<void()> onOk = nullptr);

        // 1. Geeft de getypeerde record-pointer (Data*) automatisch door aan de method
        template <typename Data, typename T, typename R>
        int execDialog(OwlDialog* dlg, Data* rec, T* target, R(T::* method)(Data*))
        {
            return execDialog(dlg, rec, (target != nullptr && method != nullptr)
                ? std::function<void()>([target, method, rec]() { (target->*method)(rec); })
                : std::function<void()>(nullptr));
        }

        template <typename Data, typename T, typename R>
        int execDialog(OwlDialog* dlg, Data* rec, T* target, R(T::* method)(const Data*))
        {
            return execDialog(dlg, rec, (target != nullptr && method != nullptr)
                ? std::function<void()>([target, method, rec]() { (target->*method)(rec); })
                : std::function<void()>(nullptr));
        }

        template <typename Data, typename T, typename R>
        int execDialog(OwlDialog* dlg, Data* rec, const T* target, R(T::* method)(const Data*) const)
        {
            return execDialog(dlg, rec, (target != nullptr && method != nullptr)
                ? std::function<void()>([target, method, rec]() { (target->*method)(rec); })
                : std::function<void()>(nullptr));
        }

        // 2. Voor methods zonder parameters of met zelf meegegeven argumenten
        template <typename T, typename R, typename... Params, typename... CallArgs>
        int execDialog(OwlDialog* dlg, void* rec, T* target, R(T::* method)(Params...), CallArgs&&... args)
        {
            return execDialog(dlg, rec, (target != nullptr && method != nullptr)
                ? std::function<void()>([target, method, args...]() { (target->*method)(args...); })
                : std::function<void()>(nullptr));
        }

        template <typename T, typename R, typename... Params, typename... CallArgs>
        int execDialog(OwlDialog* dlg, void* rec, const T* target, R(T::* method)(Params...) const, CallArgs&&... args)
        {
            return execDialog(dlg, rec, (target != nullptr && method != nullptr)
                ? std::function<void()>([target, method, args...]() { (target->*method)(args...); })
                : std::function<void()>(nullptr));
        }

    private:
        void initMainWindow();
        void processEvent();

    protected:
        void initialize();
        bool running;

    private:
        static OwlApplication* instance;
        bool ignoreNextMenuMouseUp = false;

        OwlWindow* mainWindow;
        OwlDesktop* deskTop;
        OwlEnvironment* env;

        OwlMenubar* menuBar;
        OwlStatusLine* statusLine;

        std::deque<OwlEvent> eventQueue;
    };

}


#endif
