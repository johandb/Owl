//--------------------------------------------------------------------
// File	      : OwlEnvironment.h
//
// Purpose    : Interface for the OwlEnvironment class
//
// Author     : Johan
//
// Created on : 22 mei 2009, 11:28
//--------------------------------------------------------------------

//-----------------------------------------------------------------------------------
#if defined(Uses_OwlEnvironment) && !defined( __OwlEnvironment)
#define __OwlEnvironment

//--------------------------------------------------------------------
#include <string>

//--------------------------------------------------------------------
namespace owl
{

//--------------------------------------------------------------------
class OwlEnvironment
{
public :
    std::string logfile;
    OwlLogLevel loglevel;
    char** argv;
    int argc;
};

}

#endif	/* _OWLENVIRONMENT_H */

