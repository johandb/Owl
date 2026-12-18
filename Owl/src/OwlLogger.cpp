//-----------------------------------------------------------------------------------
// Program    : OwlLogger.cpp
//
// Purpose    : Implementation of the OwlLogger class
//
// Author     : Johan den Boer
//
// Created on : 20 mei 2009, 20:27
//-----------------------------------------------------------------------------------

//-----------------------------------------------------------------------------------
#include <Owl.h>
#include <time.h>
#include <iomanip>
#include <iostream>
#include <map>

using namespace owl;

//-----------------------------------------------------------------------------------
OwlLogger* OwlLogger::instance = 0;
std::map<OwlLogLevel, std::string> enumResolver;

//-----------------------------------------------------------------------------------
OwlLogger::OwlLogger()
{
	enumResolver.insert(std::pair<OwlLogLevel, std::string>(OwlError, "Error"));
	enumResolver.insert(std::pair<OwlLogLevel, std::string>(OwlWarn, "Warn"));
	enumResolver.insert(std::pair<OwlLogLevel, std::string>(OwlInfo, "Info"));
	enumResolver.insert(std::pair<OwlLogLevel, std::string>(OwlDebug, "Debug"));
}

//-----------------------------------------------------------------------------------
OwlLogger* OwlLogger::getLogger()
{
    if(instance == 0)
    {
        instance = new OwlLogger();
    }
    return instance;
}

//-----------------------------------------------------------------------------------
void OwlLogger::initialize(const OwlLogLevel level, const std::string logfile) 
{
    this->logLevel = level;
    of.open(logfile.c_str(), std::ios::out);
    if(!of.is_open())
    {
        throw OwlException("OwlLogger::initialize - Failed to open the logfile " + logfile);
    }
    OWL_INFO("OwlLogger::initialize - completed");
}

//-----------------------------------------------------------------------------------
void OwlLogger::setLevel(const OwlLogLevel level) 
{
	this->logLevel = level;
}

std::string OwlLogger::getLogLevelName(const OwlLogLevel level) const
{
	std::string name = "?";
	std::map<OwlLogLevel, std::string>::iterator it = enumResolver.find(level);
	if (it != enumResolver.end()) {
		name = it->second;
	}
	return name;
}

//-----------------------------------------------------------------------------------
void OwlLogger::log(const OwlLogLevel level, const std::string msg)
{
    if(level <= logLevel)
    {
		time_t time_create = time(NULL);
		struct tm now;
#ifdef _WIN32
        localtime_s(&now, &time_create);
#else
        localtime_r(&time_create, &now);
#endif

        of << std::right
           << std::setw(2) << std::setfill('0') << now.tm_mday << "-"
           << std::setw(2) << std::setfill('0') << (now.tm_mon + 1) << "-"
           << std::setw(4) << (now.tm_year + 1900)  << "@"
           << std::setw(2) << std::setfill('0') << now.tm_hour << ":"
           << std::setw(2) << std::setfill('0') << now.tm_min << ":"
           << std::setw(2) << std::setfill('0') << now.tm_sec << " "
		   << std::left << std::setw(5) << std::setfill(' ') << getLogLevelName(level) << " - "
           << msg << std::endl;
    }
}
