//-----------------------------------------------------------------------------------
// Program   : OwlSubMenu.h
//
// Doel      : Interface for the OwlSubMenu class
//
// Author    : Johan den Boer
//
// Created on : 16 februari 2016, 20:27
//-----------------------------------------------------------------------------------

//-----------------------------------------------------------------------------------
#if defined(Uses_OwlSubMenu) && !defined( __OwlSubMenu)
#define __OwlSubMenu

//-----------------------------------------------------------------------------------
namespace owl
{

//-------------------------------------------------------------------------------
class OwlSubMenu : public OwlMenuItem
{
public:
	OwlSubMenu(std::string name, int cmd);
};

}

#endif
