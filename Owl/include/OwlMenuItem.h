//-----------------------------------------------------------------------------------
// Program   : OwlMenuItem.h
//
// Doel      : Interface for the OwlMenuItem class
//
// Author    : Johan den Boer
//
// Created on : 16 februari 2016, 20:27
//-----------------------------------------------------------------------------------

//-----------------------------------------------------------------------------------
#if defined(Uses_OwlMenuItem) && !defined( __OwlMenuItem)
#define __OwlMenuItem

//-----------------------------------------------------------------------------------
namespace owl
{

class OwlMenu;

//-------------------------------------------------------------------------------
class OwlMenuItem
{
public:
	OwlMenuItem(std::string aName, int aCmd, OwlMenuItem* aNext = 0);
	OwlMenuItem(std::string aName, int aCmd, OwlMenu* aMenu, OwlMenuItem* aNext);

	std::string getName();
	int getCommand();

	void append(OwlMenuItem *aNext);

	std::string name;
	int cmd;
	OwlMenuItem* next;
	OwlMenu* subMenu;
};

//-------------------------------------------------------------------------------
inline OwlMenuItem& operator + (OwlMenuItem& s, OwlMenuItem& i)
{
	s.append(&i);

	return s;
}

//-------------------------------------------------------------------------------
inline void operator += (OwlMenuItem& i1, OwlMenuItem& i2)
{
	i1 = i1 + i2;
}

//-------------------------------------------------------------------------------
inline OwlMenuItem &newLine()
{
	return *new OwlMenuItem("", 0, 0, 0);
}

}

#endif
