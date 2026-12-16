//-----------------------------------------------------------------------------------
// Program   : OwlMenu.h
//
// Doel      : Interface for the OwlMenu class
//
// Author    : Johan den Boer
//
// Created on : 16 februari 2016, 20:27
//-----------------------------------------------------------------------------------

//-----------------------------------------------------------------------------------
#if defined(Uses_OwlMenu) && !defined( __OwlMenu)
#define __OwlMenu

//-----------------------------------------------------------------------------------
namespace owl
{

class OwlMenuItem;

//-------------------------------------------------------------------------------
class OwlMenu
{
public:
	OwlMenu();
	OwlMenu(OwlMenuItem& aItems);
	~OwlMenu();

	OwlMenuItem* getMenuItems();

private:
	OwlMenuItem* items;
};

}

#endif
