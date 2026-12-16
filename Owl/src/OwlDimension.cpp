//-----------------------------------------------------------------------------------
// Program    : OwlDimension.cpp
//
// Doel       : Implementation for OwlDimension class
//
// Author     : Johan den Boer
//
// Created on : 20 mei 2009, 20:27
//-----------------------------------------------------------------------------------

//-----------------------------------------------------------------------------------
#define Uses_OwlDimension

#include <Owl.h>

using namespace owl;

OwlDimension::OwlDimension()
             : x(0), y(0), h(0), w(0)
{
}

OwlDimension::OwlDimension(int x, int y, int h, int w)
             : x(x), y(y), h(h), w(w)
{
}

OwlDimension::~OwlDimension()
{
}

void OwlDimension::setX(const int x)
{
    this->x = x;
}

void OwlDimension::setY(const int y)
{
    this->y = y;
}

void OwlDimension::setHeigth(const int h)
{
    this->h = h;
}

void OwlDimension::setWidth(const int w)
{
    this->w = w;
}

int OwlDimension::getX() const
{
    return this->x;
}

int OwlDimension::getY() const
{
    return this->y;
}

int OwlDimension::getHeight() const
{
    return this->h;
}

int OwlDimension::getWidth() const
{
    return this->w;
}

