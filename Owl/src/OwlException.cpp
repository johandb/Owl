//--------------------------------------------------------------------
// File		: OwlException.cpp
//
// Purpose	: Interface for the OwlException class
//
// Author	: Johan den Boer
//
// $Id$
//
//--------------------------------------------------------------------

//--------------------------------------------------------------------
#include <Owl.h>

using namespace owl;

//--------------------------------------------------------------------
OwlException::OwlException(const std::string message, const int errorcode)
{
	this->message   = message;
	this->errorCode = errorcode;
}

//--------------------------------------------------------------------
OwlException::~OwlException()
{
}

//--------------------------------------------------------------------
std::string OwlException::getMessage() const
{
	return this->message;
}
	
//--------------------------------------------------------------------
int OwlException::getErrorCode() const
{
	return this->errorCode;
}

