//-----------------------------------------------------------------------------------
// Program   : OwlMenuItem.cpp
//
// Doel      : Implementation of the OwlMenuItem class
//
// Author    : Johan den Boer
//
// Created on : 16 februari 2016, 20:27
//-----------------------------------------------------------------------------------

//-----------------------------------------------------------------------------------
#define Uses_OwlMenuItem
#define Uses_OwlMenu

#include <Owl.h>

using namespace owl;

//-----------------------------------------------------------------------------------
OwlMenuItem::OwlMenuItem(std::string aName, int aCmd, OwlMenuItem* aNext)
{
	next = aNext;
	cmd = aCmd;
	name = aName;
}

//-----------------------------------------------------------------------------------
OwlMenuItem::OwlMenuItem(std::string aName, int aCmd, OwlMenu* aMenu, OwlMenuItem* aNext)
{
	subMenu = aMenu;
	next = aNext;
	cmd = aCmd;
	name = aName;
}

//-----------------------------------------------------------------------------------
OwlMenuItem* OwlMenu::getMenuItems()
{
	return items;
}

//-----------------------------------------------------------------------------------
std::string OwlMenuItem::getName()
{
	return name;
}

//-----------------------------------------------------------------------------------
int OwlMenuItem::getCommand()
{
	return cmd;
}

//-----------------------------------------------------------------------------------
void OwlMenuItem::append(OwlMenuItem *aNext)
{
	OwlMenuItem* item = this;
	for (; item->next; item = item->next);
	item->next = aNext;
}

