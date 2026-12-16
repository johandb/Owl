//--------------------------------------------------------------------
// File	      : OwlException.h
//
// Purpose    : Interface for the OwlException class
//
// Author     : Johan den Boer
//
// Created on : 20 mei 2009, 20:27
//
//--------------------------------------------------------------------

//--------------------------------------------------------------------
#if defined(Uses_OwlException) && !defined( __OwlException)
#define __OwlException

//--------------------------------------------------------------------
#include <string>

//--------------------------------------------------------------------
namespace owl
{

//----------------------------------------------------------------
class OwlException
{
public:
    OwlException(const std::string message, const int errorCode = 0);
    ~OwlException();

    std::string getMessage() const;
    int getErrorCode() const;

private:
    std::string message;
    int errorCode;
};

}

#endif


