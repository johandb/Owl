//-----------------------------------------------------------------------------------
// Program    : OwlConfig.cpp
//
// Purpose    : Implementation of the OwlConfig class
//
// Author     : Johan den Boer
//
// Created on : 20 mei 2009, 20:27
//-----------------------------------------------------------------------------------

#define Uses_OwlConfig

#include <Owl.h>
#include <fstream> 
#include <sstream>
#include <vector>

using namespace owl;

//---------------------------------------------------------------------
OwlConfig::OwlConfig(const std::string filename) 
{
	parse(filename);
}

//---------------------------------------------------------------------
void OwlConfig::parse(const std::string filename)
{
	std::ifstream is(filename.c_str());	
	
	if(is.is_open()) {
		std::string line;
		while (std::getline(is, line)) 
		{
			if(line[0] != '#' && line[0] != ';') {
				std::stringstream ss(line);
				std::string tok;
				std::vector<std::string> values;
				while(getline(ss, tok, '=')) {
					values.push_back(tok);
				}
				if(values.size() == 2) {
					setProperty(values[0], values[1]);
				} else if(values.size() == 1) {
					setProperty(values[0], "");
				}
			}
		}
		is.close();
	}
}

//---------------------------------------------------------------------
std::string OwlConfig::getProperty(const std::string propertyName) 
{
	std::string value;
	std::map<std::string, std::string>::iterator it = properties.find(propertyName);
	if(it != properties.end()) {
		value = it->second;
	}
	return value;	
}

//---------------------------------------------------------------------
void OwlConfig::setProperty(const std::string propertyName, const std::string propertyValue) 
{
	properties.insert (std::pair<std::string, std::string>(propertyName, propertyValue));	
}

//---------------------------------------------------------------------
std::string OwlConfig::toString()
{
	std::stringstream ss;
	std::map<std::string, std::string>::iterator it = properties.begin();
	for (it = properties.begin(); it != properties.end(); ++it) {
		if(it != properties.begin()) {
			ss << ", ";
		}
   		ss << it->first << " => " << it->second;
	}
	return ss.str();
}

//---------------------------------------------------------------------
size_t OwlConfig::size() const
{
	return properties.size();
}



