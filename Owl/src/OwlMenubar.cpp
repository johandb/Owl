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
#define Uses_OwlApplication
#define Uses_OwlMenubar
#define Uses_OwlWindow
#define Uses_OwlEvent

#include <Owl.h>

using namespace owl;

//-----------------------------------------------------------------------------------
OwlMenuItem::OwlMenuItem(std::string name, int cmd)
	: subMenu(0), next(0), name(name), cmd(cmd), action(nullptr)
{
}

//-----------------------------------------------------------------------------------
OwlMenuItem::OwlMenuItem(std::string name, ActionCallback action)
	: subMenu(0), next(0), name(name), cmd(0), action(action)
{
}

//-----------------------------------------------------------------------------------
std::string OwlMenuItem::getName()
{
	return name;
}

//-----------------------------------------------------------------------------------
bool OwlMenuItem::hasAction() const
{
	return action != nullptr;
}

//-----------------------------------------------------------------------------------
void OwlMenuItem::executeAction()
{
	if (action != nullptr)
	{
		action();
	}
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
		OwlMenuItem* temp = items;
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

namespace
{
	int visibleMenuTextLength(const std::string& name)
	{
		int visibleLen = 0;
		for (size_t i = 0; i < name.length(); ++i)
		{
			if (name[i] != kbTilde)
			{
				++visibleLen;
			}
		}
		return visibleLen;
	}
}

//-----------------------------------------------------------------------------------
bool OwlMenubar::getSubMenuBounds(int& startX, int& startY, int& boxWidth, int& itemCount) const
{
	if (currentMenu == 0 || currentMenu->subMenu == 0)
	{
		return false;
	}

	OwlDimension dimension = getDimensions();

	int activeMenuX = 0;
	if (menus != 0)
	{
		int l = 2;
		for (OwlMenuItem* top = menus->getItems(); top != 0; top = top->next)
		{
			if (top == currentMenu)
			{
				activeMenuX = l - 1;
				break;
			}
			l += visibleMenuTextLength(top->getName()) + 2;
		}
	}

	int maxWidth = 0;
	itemCount = 0;
	for (OwlMenuItem* item = currentMenu->subMenu->getItems(); item != 0; item = item->next)
	{
		int vis = visibleMenuTextLength(item->getName());
		if (vis > maxWidth)
		{
			maxWidth = vis;
		}
		++itemCount;
	}

	boxWidth = maxWidth + 4;
	startY = dimension.getY() + 1;
	startX = activeMenuX;
	if (startX + boxWidth > dimension.getWidth())
	{
		startX = dimension.getWidth() - boxWidth;
	}
	return true;
}

//-----------------------------------------------------------------------------------
bool OwlMenubar::activateMenuItem(OwlMenuItem* item, OwlEvent* event)
{
	if (item == 0 || item->getName().empty() ||
		(item->getCmd() == 0 && !item->hasAction()))
	{
		return false;
	}

	active = false;
	setState(sfSelected, false);
	currentItem = 0;

	if (item->hasAction())
	{
		// Teken het scherm direct met gesloten menu voordat de actie (zoals openShell) draait
		if (OwlApplication* app = OwlApplication::getInstance())
		{
			if (OwlDesktop* dt = app->getDesktop())
			{
				dt->show();
			}
		}

		event->clear();
		item->executeAction();
	} else
	{
		event->eventType = commandEvent;
		event->command = item->getCmd();
		event->key = 0;
	}
	return true;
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
	int startX = 0;
	int startY = 0;
	int boxWidth = 0;
	int itemCount = 0;
	if (active && getSubMenuBounds(startX, startY, boxWidth, itemCount)) {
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

		// In OwlMenubar::paint(), vervang het tekenen van het uitklapmenu (stap 2) door:
#ifdef OWL_WIDE_CURSES
		attr_t teeLeft = 0x251C;  // ├
		attr_t teeRight = 0x2524; // ┤
#else
		attr_t teeLeft = bLTEE;
		attr_t teeRight = bRTEE;
#endif

		// Bovenrand
		b.moveChar(owlSingleUL, 0, 1, cMenu);
		b.moveChar(owlSingleHL, 1, boxWidth - 2, cMenu);
		b.moveChar(owlSingleUR, boxWidth - 1, 1, cMenu);
		b.writeLine(startY, startX, boxWidth, 1);

		// Submenu-items
		int curY = startY + 1;
		while (subItem != 0)
		{
			std::string itemName = subItem->getName();

			if (itemName.empty())
			{
				b.moveChar(teeLeft, 0, 1, cMenu);
				b.moveChar(owlSingleHL, 1, boxWidth - 2, cMenu);
				b.moveChar(teeRight, boxWidth - 1, 1, cMenu);
			}
			else
			{
				bool isSelectedItem = (subItem == currentItem);
				attr_t rowColor = isSelectedItem ? cItemsel : cMenu;
				attr_t hotColor = isSelectedItem ? cItemhot : cSelhotMenu;

				b.moveChar(owlSingleVL, 0, 1, cMenu);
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
				b.moveChar(owlSingleVL, boxWidth - 1, 1, cMenu);
			}

			b.writeLine(curY++, startX, boxWidth, 1);
			subItem = subItem->next;
		}

		// Onderrand
		b.moveChar(owlSingleLL, 0, 1, cMenu);
		b.moveChar(owlSingleHL, 1, boxWidth - 2, cMenu);
		b.moveChar(owlSingleLR, boxWidth - 1, 1, cMenu);
		b.writeLine(curY, startX, boxWidth, 1);
	}
}

//-----------------------------------------------------------------------------------
void OwlMenubar::handleEvent(OwlEvent* event)
{
	// Laat eerst eventuele child-windows het event afhandelen
	OwlWindow::handleEvent(event);

	if (event->eventType == mouseEvent)
	{
		OwlDimension dimension = getDimensions();
		int mx = event->mouseX;
		int my = event->mouseY;

		// A. Klik op de menubalk zelf (regel 0): hoofdmenu openen of wisselen
		if (my == dimension.getY() && menus != 0)
		{
			OwlMenuItem* p = menus->getItems();
			int l = 2;
			while (p != 0)
			{
				int visibleLen = 0;
				std::string name = p->getName();
				for (size_t i = 0; i < name.length(); ++i)
				{
					if (name[i] != kbTilde)
					{
						++visibleLen;
					}
				}

				if (mx >= l - 1 && mx <= l + visibleLen)
				{
					active = true;
					setState(sfSelected, true);
					currentMenu = p;
					currentItem = (p->subMenu) ? p->subMenu->getItems() : 0;
					event->clear();
					return;
				}

				p = p->next;
				l += visibleLen + 2;
			}

			// Klik op lege plek op regel 0: sluit open menu
			if (active)
			{
				active = false;
				setState(sfSelected, false);
				currentItem = 0;
				event->clear();
			}
			return;
		}

		// B. Menu staat open en er wordt lager op het scherm geklikt
		int startX = 0;
		int startY = 0;
		int boxWidth = 0;
		int itemCount = 0;
		if (active && getSubMenuBounds(startX, startY, boxWidth, itemCount))
		{
			if (mx > startX && mx < startX + boxWidth - 1 &&
				my >= startY + 1 && my <= startY + itemCount)
			{
				int targetIdx = my - (startY + 1);
				OwlMenuItem* chosen = currentMenu->subMenu->getItems();
				for (int idx = 0; idx < targetIdx && chosen != 0; ++idx)
				{
					chosen = chosen->next;
				}

				if (activateMenuItem(chosen, event))
				{
					return;
				}
			}

			// Klik buiten het uitklapmenu: sluit het menu
			active = false;
			setState(sfSelected, false);
			currentItem = 0;
			event->clear();
		}
		return;
	}

	if (event->eventType != keyEvent)
	{
		return;
	}

	// 1. Menu activeren met F10 of Alt+<letter> als het nog gesloten is
	if (!active)
	{
		if (event->key == KEY_F(10))
		{
			active = true;
			setState(sfSelected, true);
			currentMenu = menus ? menus->getItems() : 0;
			currentItem = (currentMenu && currentMenu->subMenu) ? currentMenu->subMenu->getItems() : 0;
			event->clear();
			return;
		}

		char altChar = altKeyToChar(event->key);
		if (altChar != 0 && menus != 0)
		{
			OwlMenuItem* top = menus->getItems();
			while (top != 0)
			{
				if (getHotKey(top->getName()) == altChar)
				{
					active = true;
					setState(sfSelected, true);
					currentMenu = top;
					currentItem = (top->subMenu) ? top->subMenu->getItems() : 0;
					event->clear();
					return;
				}
				top = top->next;
			}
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
			setState(sfSelected, false);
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
			activateMenuItem(currentItem, event);
			break;

		default:
		{
			char pressed = 0;
			char altChar = altKeyToChar(event->key);
			if (altChar != 0)
			{
				pressed = altChar;
			}
			else if (event->key >= 32 && event->key <= 126)
			{
				pressed = static_cast<char>(tolower(static_cast<unsigned char>(event->key)));
			}

			if (pressed != 0)
			{
				// Eerst zoeken in het huidige open submenu (bij losse letter)
				if (altChar == 0 && subHead)
				{
					OwlMenuItem* item = subHead;
					while (item != 0)
					{
						if (getHotKey(item->getName()) == pressed &&
							(item->getCmd() != 0 || item->hasAction()))
						{
							OwlMenuItem* chosen = item;
							active = false;
							setState(sfSelected, false);

							if (chosen->hasAction())
							{
								event->clear();
								chosen->executeAction();
							}
							else
							{
								event->eventType = commandEvent;
								event->command = chosen->getCmd();
								event->key = 0;
							}
							return;
						}
						item = item->next;
					}
				}

				// Daarna zoeken bij de hoofdmenu's op de menubalk (zoals ~F~ile, ~E~dit, ~H~elp)
				if (menus != 0)
				{
					OwlMenuItem* top = menus->getItems();
					while (top != 0)
					{
						if (getHotKey(top->getName()) == pressed)
						{
							currentMenu = top;
							currentItem = (top->subMenu) ? top->subMenu->getItems() : 0;
							event->clear();
							return;
						}
						top = top->next;
					}
				}
			}
			break;
		}
		}
	}
}



