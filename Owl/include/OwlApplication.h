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

//-----------------------------------------------------------------------------------
namespace owl
{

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
        virtual void handleEvent(OwlEvent* event);
        void getEvent(OwlEvent* event);

        OwlEnvironment* getEnvironment() const;

    private:
        void initMainWindow();
        void processEvent();

    protected:
        void initialize() throw (OwlException);
        bool running;

    private:
        static OwlApplication* instance;

        OwlWindow* mainWindow;
        OwlDesktop* deskTop;
        OwlEnvironment* env;

        OwlMenubar* menuBar;
    };

}


#endif
