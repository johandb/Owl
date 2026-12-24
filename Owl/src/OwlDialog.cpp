//-----------------------------------------------------------------------------------
// Program    : OwlDialog.cpp
//
// Doel       : Implementation for OwlDialog class
//
// Author     : Johan den Boer
//-----------------------------------------------------------------------------------

#define Uses_OwlDialog
#define Uses_OwlInputLine
#define Uses_OwlFrameWindow
#define Uses_OwlDesktop
#define Uses_OwlApplication
#define Uses_OwlMessageBox
#define Uses_OwlEvent
#define Uses_OwlKey

#include <Owl.h>

using namespace owl;

//-----------------------------------------------------------------------------------
OwlDialog::OwlDialog(int x, int y, int h, int w, const std::string& title)
    : OwlFrameWindow(x, y, h, w, title)
{
    setState(sfModal, true);
    setState(sfSelectable, true);
    setState(sfTopLevel, true);
}

//-----------------------------------------------------------------------------------
OwlDialog::OwlDialog(int h, int w, const std::string& title)
    : OwlFrameWindow(0, 0, h, w, title)
{
    setState(sfModal, true);
    setState(sfSelectable, true);
    setState(sfTopLevel, true);

    OwlDesktop* desk = OwlApplication::getInstance()->getDesktop();
    int x = (desk->desktopWidth() - w) / 2;
    int y = (desk->desktopHeight() - h) / 2;
    if (x < 0) x = 0;
    if (y < 0) y = 0;

    OwlDimension dim;
    dim.setX(x);
    dim.setY(y);
    dim.setWidth(w);
    dim.setHeigth(h);
    setDimensions(dim);
}

//-----------------------------------------------------------------------------------
OwlDialog::~OwlDialog()
{
}

//-----------------------------------------------------------------------------------
void OwlDialog::handleEvent(OwlEvent* event)
{
    // 1. Laat controls binnen de dialoog eerst het event verwerken (typen, TAB, knoppen, Alt-sneltoetsen)
    OwlFrameWindow::handleEvent(event);

    // 2. Elke knop die een commandEvent oplevert (cmOK, cmCancel, of eigen cm...) sluit de dialoog
    if (event->eventType == commandEvent)
    {
        if (event->command == cmOK)
        {
            if (valid(cmOK))
            {
                endModal(cmOK);
            }
            event->clear();
            return;
        }
        if (event->command == cmCancel || event->command == cmClose)
        {
            endModal(event->command);
            event->clear();
            return;
        }
    }

    // 3. ESC sluit de dialoog standaard met cmCancel
    if (event->eventType == keyEvent && event->key == kbEsc)
    {
        event->clear();
        endModal(cmCancel);
        return;
    }

    // 4. Enter in een niet-knop (zoals OwlInputLine) activeert de knop met sfDefault
    if (event->eventType == keyEvent &&
        (event->key == kbReturn || event->key == kbEnter || event->key == KEY_ENTER))
    {
        for (WL it = childList.begin(); it != childList.end(); ++it)
        {
            OwlWindow* child = *it;
            if (child != nullptr && child->getState(sfDefault))
            {
                OwlEvent triggerEvent;
                triggerEvent.clear();
                triggerEvent.eventType = keyEvent;
                triggerEvent.key = kbSpace;

                bool wasSelected = child->getState(sfSelected);
                child->setState(sfSelected, true);
                child->handleEvent(&triggerEvent);
                child->setState(sfSelected, wasSelected);

                if (triggerEvent.eventType == commandEvent && triggerEvent.command != 0)
                {
                    event->clear();
                    if (valid(triggerEvent.command))
                    {
                        endModal(triggerEvent.command);
                    }
                }
                break;
            }
        }
    }
}

//-----------------------------------------------------------------------------------
bool OwlDialog::valid(int command)
{
    if (command == cmOK)
    {
        for (WL it = childList.begin(); it != childList.end(); ++it)
        {
            OwlInputLine* input = dynamic_cast<OwlInputLine*>(*it);
            if (input != nullptr && !input->validate(true))
            {
                input->select(); // Zet focus direct terug op het ongeldige invoerveld
                return false;
            }
        }
    }
    return true;
}

//-----------------------------------------------------------------------------------
int owl::execDialog(OwlDialog* dialog, void* data, bool autoDelete)
{
    if (dialog == nullptr)
    {
        return cmCancel;
    }

    if (data != nullptr)
    {
        dialog->setRecord(data);
    }

    OwlDesktop* desk = OwlApplication::getInstance()->getDesktop();
    int result = desk->execView(dialog, false);

    if (data != nullptr && result != cmCancel)
    {
        dialog->getRecord(data);
    }

    if (autoDelete)
    {
        delete dialog;
    }

    return result;
}
