//--------------------------------------------------------------------
// File	      : OwlConfig.h
//
// Purpose    : Interface for the OwlConfig class
//
// Author     : Johan den Boer
//
// Created on : 20 mei 2009, 20:27
//
//--------------------------------------------------------------------

//--------------------------------------------------------------------
#if defined(Uses_OwlConfig) && !defined( __OwlConfig)
#define __OwlConfig

#include <map>
#include <string>
 
//--------------------------------------------------------------------
namespace owl
{

class OwlConfig
{
private :
	void parse(const std::string filename);
		
public :
	OwlConfig(const std::string filename);
	
	std::string getProperty(const std::string propertyName);
	void setProperty(const std::string propertyName, const std::string propertyValue);
	
	std::string toString();
	size_t size() const;
	
private :
	std::map<std::string, std::string> properties;	
};

}

#endif
