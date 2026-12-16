//-----------------------------------------------------------------------------------
// Program   : OwlMenu.cpp
//
// Doel      : Implementation of the OwlMenu class
//
// Author    : Johan den Boer
//
// Created on : 16 februari 2016, 20:27
//-----------------------------------------------------------------------------------

//-----------------------------------------------------------------------------------
#define Uses_OwlMenu

#include <Owl.h>

using namespace owl;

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

