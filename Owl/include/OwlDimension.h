//-----------------------------------------------------------------------------------
// Program    : OwlDimension.h
//
// Purpose    : Interface for the OwlDimension class
//
// Author     : Johan den Boer
//
// Created on : 20 mei 2009, 20:27
//-----------------------------------------------------------------------------------

//-----------------------------------------------------------------------------------
#if defined(Uses_OwlDimension) && !defined( __OwlDimension)
#define __OwlDimension

//-----------------------------------------------------------------------------------
namespace owl
{

//-------------------------------------------------------------------------------
class OwlDimension
{
public:
    OwlDimension();
    OwlDimension(int x, int y, int h, int w);
    ~OwlDimension ();

    void setX(const int x);
    void setY(const int y);
    void setHeigth(const int h);
    void setWidth(const int w);

    int getX() const;
    int getY() const;
    int getHeight() const;
    int getWidth() const;

private:
    int x;
    int y;
    int h;
    int w;
};

}

#endif

