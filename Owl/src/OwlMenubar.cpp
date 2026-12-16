//-----------------------------------------------------------------------------------
// Program   : OwlMenubar.cpp
//
// Doel      : Implementation of the OwlMenubar class
//
// Author    : Johan den Boer
//
// Created on : 16 februari 2016, 20:27
//-----------------------------------------------------------------------------------

//-----------------------------------------------------------------------------------
#define Uses_OwlMenubar
#define Uses_OwlWindow
#define Uses_OwlEvent

#include <Owl.h>

using namespace owl;

//-----------------------------------------------------------------------------------
OwlMenuItem::OwlMenuItem(std::string name, int cmd)
    : subMenu(0), next(0), name(name), cmd(cmd)
{
}

//-----------------------------------------------------------------------------------
std::string OwlMenuItem::getName()
{
	return name;
}

//-----------------------------------------------------------------------------------
int OwlMenuItem::getCmd()
{
	return cmd;
}

//-----------------------------------------------------------------------------------
OwlSubMenu::OwlSubMenu(std::string name, int cmd)
	       : OwlMenuItem(name, cmd)
{
}

//-----------------------------------------------------------------------------------
OwlMenu::OwlMenu()
{
	items = 0;
}

//-----------------------------------------------------------------------------------
OwlMenu::OwlMenu(OwlMenuItem& aItems)
{
	items = &aItems;
}

//-----------------------------------------------------------------------------------
OwlMenu::~OwlMenu()
{
	while (items != 0)
	{
		OwlMenuItem *temp = items;
		items = items->next;
		delete(temp);
	}
}

//-----------------------------------------------------------------------------------
OwlMenuItem* OwlMenu::getItems()
{
	return items;
}

//-----------------------------------------------------------------------------------
OwlMenuItem* OwlMenubar::getNextItem(OwlMenuItem* head, OwlMenuItem* current)
{
    if (!head || !current) return head;

    // Als er een volgend item is, geef die terug; anders spring terug naar het begin (wrap-around)
    return (current->next != 0) ? current->next : head;
}

//-----------------------------------------------------------------------------------
OwlMenuItem* OwlMenubar::getPrevItem(OwlMenuItem* head, OwlMenuItem* current)
{
    if (!head || !current) return head;

    OwlMenuItem* temp = head;

    // Als we al bij het eerste item zijn, zoek dan het allerlaatste item in de lijst
    if (current == head)
    {
        while (temp->next != 0)
        {
            temp = temp->next;
        }
        return temp;
    }

    // Zoek het item dat vlak voor 'current' staat
    while (temp->next != 0 && temp->next != current)
    {
        temp = temp->next;
    }
    return temp;
}

//-----------------------------------------------------------------------------------
OwlMenubar::OwlMenubar(OwlMenu& menus)
    : OwlWindow(0, 0, 1, COLS), menus(&menus),
    active(false), currentMenu(0), currentItem(0)
{
    setState(sfSelectable, false);
}

//-----------------------------------------------------------------------------------
OwlMenubar::OwlMenubar(OwlSubMenu& aMenus)
    : OwlWindow(0, 0, 1, COLS),
    active(false), currentMenu(0), currentItem(0)
{
    setState(sfSelectable, false);
    menus = new OwlMenu(aMenus);
}

//-----------------------------------------------------------------------------------
char OwlMenubar::getHotKey(const std::string& name)
{
    size_t pos = name.find(kbTilde);
    if (pos != std::string::npos && pos + 1 < name.length())
    {
        return tolower(name[pos + 1]);
    }
    return 0;
}

//-----------------------------------------------------------------------------------
void OwlMenubar::paint()
{
    OwlDisplay b;
    OwlDimension dimension = getDimensions();

    // 1. Teken de lege menubalk over de gehele breedte
    b.moveChar(kbSpace, 0, dimension.getWidth(), cMenu);

    int activeMenuX = 0;

    if (menus != 0)
    {
        OwlMenuItem* p = menus->getItems();
        int l = 2;

        while (p != 0)
        {
            std::string name = p->getName();
            bool isSelectedMenu = (active && p == currentMenu);

            if (isSelectedMenu)
            {
                activeMenuX = l - 1;
            }

            // Gebruik jouw exacte constanten uit OwlDisplay.h
            attr_t normalColor = isSelectedMenu ? cItemsel : cMenu;
            attr_t hotColor = isSelectedMenu ? cItemhot : cSelhotMenu;

            if (isSelectedMenu)
            {
                b.moveChar(kbSpace, l - 1, 1, normalColor);
            }

            for (unsigned int i = 0; i < name.length(); i++)
            {
                if (name[i] != kbTilde)
                {
                    b.moveChar(name[i], l, 1, normalColor);
                    l++;
                }
                else
                {
                    i++; // Sla openingstilde over
                    if (i < name.length())
                    {
                        b.moveChar(name[i], l, 1, hotColor);
                        l++;
                        if (i + 1 < name.length() && name[i + 1] == kbTilde)
                        {
                            i++; // Sla sluittilde over
                        }
                    }
                }
            }

            if (isSelectedMenu)
            {
                b.moveChar(kbSpace, l, 1, normalColor);
            }

            p = p->next;
            l += 2;
        }
    }

    b.writeLine(dimension.getY(), dimension.getX(), dimension.getWidth(), dimension.getHeight());

    // 2. Teken het uitklapmenu als de menubalk actief is
    if (active && currentMenu != 0 && currentMenu->subMenu != 0)
    {
        OwlMenuItem* subItem = currentMenu->subMenu->getItems();

        // Bereken de breedte op basis van het langste item
        int maxWidth = 0;
        OwlMenuItem* temp = subItem;
        while (temp != 0)
        {
            int visibleLen = 0;
            std::string itemName = temp->getName();
            for (unsigned int i = 0; i < itemName.length(); i++)
            {
                if (itemName[i] != kbTilde) visibleLen++;
            }
            if (visibleLen > maxWidth) maxWidth = visibleLen;
            temp = temp->next;
        }

        int boxWidth = maxWidth + 4;
        int startY = dimension.getY() + 1;
        int startX = activeMenuX;

        if (startX + boxWidth > dimension.getWidth())
        {
            startX = dimension.getWidth() - boxWidth;
        }

        // Bovenrand
        b.moveChar(bUL, 0, 1, cMenu);
        b.moveChar(bHL, 1, boxWidth - 2, cMenu);
        b.moveChar(bUR, boxWidth - 1, 1, cMenu);
        b.writeLine(startY, startX, boxWidth, 1);

        // Submenu-items
        int curY = startY + 1;
        while (subItem != 0)
        {
            std::string itemName = subItem->getName();

            if (itemName.empty())
            {
                // Scheidingslijn met jouw bLTEE en bRTEE constanten!
                b.moveChar(bLTEE, 0, 1, cMenu);
                b.moveChar(bHL, 1, boxWidth - 2, cMenu);
                b.moveChar(bRTEE, boxWidth - 1, 1, cMenu);
            }
            else
            {
                bool isSelectedItem = (subItem == currentItem);
                attr_t rowColor = isSelectedItem ? cItemsel : cMenu;
                attr_t hotColor = isSelectedItem ? cItemhot : cSelhotMenu;

                b.moveChar(bVL, 0, 1, cMenu);
                b.moveChar(kbSpace, 1, boxWidth - 2, rowColor);

                int col = 2;
                for (unsigned int i = 0; i < itemName.length(); i++)
                {
                    if (itemName[i] != kbTilde)
                    {
                        b.moveChar(itemName[i], col++, 1, rowColor);
                    }
                    else
                    {
                        i++;
                        if (i < itemName.length())
                        {
                            b.moveChar(itemName[i], col++, 1, hotColor);
                            if (i + 1 < itemName.length() && itemName[i + 1] == kbTilde)
                            {
                                i++;
                            }
                        }
                    }
                }
                b.moveChar(bVL, boxWidth - 1, 1, cMenu);
            }

            b.writeLine(curY++, startX, boxWidth, 1);
            subItem = subItem->next;
        }

        // Onderrand
        b.moveChar(bLL, 0, 1, cMenu);
        b.moveChar(bHL, 1, boxWidth - 2, cMenu);
        b.moveChar(bLR, boxWidth - 1, 1, cMenu);
        b.writeLine(curY, startX, boxWidth, 1);
    }
}

//-----------------------------------------------------------------------------------
void OwlMenubar::handleEvent(OwlEvent* event)
{
    // Laat eerst eventuele child-windows het event afhandelen
    OwlWindow::handleEvent(event);

    if (event->eventType != keyEvent)
    {
        return;
    }

    // 1. Menu activeren met F10 als het nog gesloten is
    if (!active)
    {
        if (event->key == KEY_F(10))
        {
            active = true;
            currentMenu = menus ? menus->getItems() : 0;

            // Selecteer direct het eerste item in het uitklapmenu (indien aanwezig)
            if (currentMenu && currentMenu->subMenu)
            {
                currentItem = currentMenu->subMenu->getItems();
            }
            event->clear();
        }
        return;
    }

    // 2. Navigatie als het menu actief is
    if (active && currentMenu != 0)
    {
        OwlMenuItem* subHead = currentMenu->subMenu ? currentMenu->subMenu->getItems() : 0;

        switch (event->key)
        {
        case kbEsc: // ESC-toets: sluit het menu
            active = false;
            currentItem = 0;
            event->clear();
            break;

        case kbRight: // Volgende hoofdmenu
            currentMenu = getNextItem(menus->getItems(), currentMenu);
            currentItem = (currentMenu && currentMenu->subMenu) ? currentMenu->subMenu->getItems() : 0;
            event->clear();
            break;

        case kbLeft: // Vorige hoofdmenu
            currentMenu = getPrevItem(menus->getItems(), currentMenu);
            currentItem = (currentMenu && currentMenu->subMenu) ? currentMenu->subMenu->getItems() : 0;
            event->clear();
            break;

        case kbDown: // Volgende item in het submenu
            if (subHead)
            {
                currentItem = getNextItem(subHead, currentItem);
                // Sla eventuele scheidingslijnen (newLine() heeft naam "") over
                if (currentItem && currentItem->getName().empty())
                {
                    currentItem = getNextItem(subHead, currentItem);
                }
            }
            event->clear();
            break;

        case kbUp: // Vorige item in het submenu
            if (subHead)
            {
                currentItem = getPrevItem(subHead, currentItem);
                // Sla eventuele scheidingslijnen over
                if (currentItem && currentItem->getName().empty())
                {
                    currentItem = getPrevItem(subHead, currentItem);
                }
            }
            event->clear();
            break;

        case kbReturn:  // Enter-toets (Unix/Linux)
        case kbEnter:   // Enter-toets (Numpad)
        case KEY_ENTER: // Enter
            if (currentItem != 0 && currentItem->getCmd() != 0)
            {
                // Sluit het menu
                active = false;

                // Zet het toets-event om in een commando-event!
                event->eventType = commandEvent;
                event->command = currentItem->getCmd();
                event->key = 0;
            }
            break;
        default:
            // Controleer of de ingedrukte toets een sneltoets in het huidige submenu is
            if (subHead && event->key >= 32 && event->key <= 126)
            {
                char pressed = tolower(event->key);
                OwlMenuItem* item = subHead;
                while (item != 0)
                {
                    if (getHotKey(item->getName()) == pressed && item->getCmd() != 0)
                    {
                        active = false;
                        event->eventType = commandEvent;
                        event->command = item->getCmd();
                        event->key = 0;
                        break;
                    }
                    item = item->next;
                }
            }
            break;
        }
    }
}



