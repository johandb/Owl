//-----------------------------------------------------------------------------------
// Program    : OwlLogger.h
//
// Purpose    : Interface for the OwlLogger class
//
// Author     : Johan den Boer
//
// Created on : 20 mei 2009, 20:27
//-----------------------------------------------------------------------------------

//--------------------------------------------------------------------
#if defined(Uses_OwlLogger) && !defined( __OwlLogger)
#define __OwlLogger

//-----------------------------------------------------------------------------------
#include <sstream>
#include <string>
#include <fstream>

#include "OwlException.h"

#ifdef _MSC_VER
#pragma warning( disable : 4290 )
#endif

enum OwlLogLevel {OwlError, OwlWarn, OwlInfo, OwlDebug};

//-----------------------------------------------------------------------------------
namespace owl
{

#define OWL_INFO(msg)                                   \
{                                                       \
    std::stringstream s;                                \
    s << msg;                                           \
    OwlLogger::getLogger()->log(OwlInfo, s.str());      \
}

#define OWL_DEBUG(msg)                                  \
{                                                       \
    std::stringstream s;                                \
    s << msg;                                           \
    OwlLogger::getLogger()->log(OwlDebug, s.str());     \
}

#define OWL_ERROR(msg)                                  \
{                                                       \
    std::stringstream s;                                \
    s << msg;                                           \
    OwlLogger::getLogger()->log(OwlError, s.str());     \
}

#define OWL_WARN(msg)                                   \
{                                                       \
    std::stringstream s;                                \
    s << msg;                                           \
    OwlLogger::getLogger()->log(OwlWarn, s.str());     	\
}

//-----------------------------------------------------------------------------------
class OwlLogger
{
public:
    static OwlLogger* getLogger();

    void initialize(const OwlLogLevel level, const std::string logfile);
    void log(const OwlLogLevel level, const std::string msg);
    
    void setLevel(const OwlLogLevel level);

private :
    OwlLogger();
    std::string getLogLevelName(const OwlLogLevel level) const;
    
private:
    static OwlLogger* instance;
    OwlLogLevel logLevel;
    std::ofstream of;
};

}

#endif


