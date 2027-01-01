//-----------------------------------------------------------------------------------
// Program    : OwlTest4.cpp
//
// Purpose    : Test program Owl
//
// Author     : Johan den Boer
//
// Created on : 13 februari 2016, 20:27
//-----------------------------------------------------------------------------------

#include <iostream>

class OwlTest4
{
public:
	OwlTest4();
	~OwlTest4();

private:
	void initialize();
};

OwlTest4::OwlTest4()
{
	initialize();
}

OwlTest4::~OwlTest4()
{

}

void OwlTest4::initialize()
{

}

int OwlTestApp4()
{
    OwlTest4 app;
	return 0;
}