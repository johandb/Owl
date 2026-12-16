//-----------------------------------------------------------------------------------
// Program   : OwlMenubar.h
//
// Doel      : Interface for the OwlMenubar class
//
// Author    : Johan den Boer
//
// Created on : 16 februari 2016, 20:27
//-----------------------------------------------------------------------------------

//-----------------------------------------------------------------------------------
#if defined(Uses_OwlMenubar) && !defined( __OwlMenubar)
#define __OwlMenubar

//-----------------------------------------------------------------------------------
namespace owl
{

class OwlMenu;

//-------------------------------------------------------------------------------
class OwlMenuItem
{
public : 
	OwlMenuItem(std::string name, int cmd);

	std::string getName();
	int getCmd();

	OwlMenu* subMenu;
	OwlMenuItem* next;

private:
	std::string name;
	int cmd;
};

//-------------------------------------------------------------------------------
inline OwlMenuItem &newLine()
{
	return *new OwlMenuItem("", 0);
}

//-------------------------------------------------------------------------------
class OwlSubMenu : public OwlMenuItem
{
public:
	OwlSubMenu(std::string name, int cmd);
};


//-------------------------------------------------------------------------------
class OwlMenu
{
public:
	OwlMenu();
	OwlMenu(OwlMenuItem& aItems);
	~OwlMenu();

	OwlMenuItem* getItems();

private:
	OwlMenuItem* items;
};

//-----------------------------------------------------------------------------------
inline OwlSubMenu& operator + (OwlSubMenu& s, OwlMenuItem& i)
{
	OwlSubMenu* sub = &s;
	while (sub->next != 0)
		sub = (OwlSubMenu *)(sub->next);

	if (sub->subMenu == 0)
		sub->subMenu = new OwlMenu(i);
	else
	{
		OwlMenuItem* cur = sub->subMenu->getItems();
		while (cur->next != 0)
			cur = cur->next;
		cur->next = &i;
	}
	return s;
}

//-----------------------------------------------------------------------------------
inline OwlSubMenu& operator + (OwlSubMenu& s1, OwlSubMenu& s2)
{
	OwlMenuItem* cur = &s1;
	while (cur->next != 0)
		cur = cur->next;
	cur->next = &s2;
	return s1;
}

//-------------------------------------------------------------------------------
class OwlMenubar : public OwlWindow
{
public:
	OwlMenubar(OwlMenu& menus);
	OwlMenubar(OwlSubMenu& aMenu);

	virtual void paint();
	char getHotKey(const std::string& name);
	virtual void handleEvent(OwlEvent* event); // Toegevoegd

private:
	OwlMenu* menus;

	// Status-variabelen voor navigatie
	bool active;                 // Is de menubalk momenteel geopend/actief?
	OwlMenuItem* currentMenu;    // Huidige geselecteerde hoofdmenu (bijv. "File")
	OwlMenuItem* currentItem;    // Huidige geselecteerde item in het uitklapmenu

	// Hulpmethodes om door je linked-list te navigeren
	OwlMenuItem* getPrevItem(OwlMenuItem* head, OwlMenuItem* current);
	OwlMenuItem* getNextItem(OwlMenuItem* head, OwlMenuItem* current);
};

}

#endif
