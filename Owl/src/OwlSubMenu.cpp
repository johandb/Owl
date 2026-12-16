//-----------------------------------------------------------------------------------
// Program   : OwlSubMenu.cpp
//
// Doel      : Implementation of the OwlSubMenu class
//
// Author    : Johan den Boer
//
// Created on : 16 februari 2016, 20:27
//-----------------------------------------------------------------------------------

//-----------------------------------------------------------------------------------
#define Uses_OwlSubMenu
#define Uses_OwlMenuItem
#define Uses_OwlMenu

#include <Owl.h>

using namespace owl;

//-----------------------------------------------------------------------------------
OwlSubMenu::OwlSubMenu(std::string name, int cmd)
	       : OwlMenuItem(name, cmd)
{
}

//-----------------------------------------------------------------------------------
OwlSubMenu& operator + (OwlSubMenu& s, OwlMenuItem& i)
{
	OwlSubMenu* sub = &s;
	while (sub->next != 0)
		sub = (OwlSubMenu *)(sub->next);

	if (sub->subMenu == 0)
		sub->subMenu = new OwlMenu(i);
	else
	{
		OwlMenuItem* cur = sub->subMenu->getMenuItems();
		while (cur->next != 0)
			cur = cur->next;
		cur->next = &i;
	}
	return s;
}

//-----------------------------------------------------------------------------------
OwlSubMenu& operator + (OwlSubMenu& s1, OwlSubMenu& s2)
{
	OwlMenuItem* cur = &s1;
	while (cur->next != 0)
		cur = cur->next;
	cur->next = &s2;
	return s1;
}

