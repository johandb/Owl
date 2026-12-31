//-----------------------------------------------------------------------------------
// Program    : OwlTest4.cpp
//
// Purpose    : Test program Owl
//
// Author     : Johan den Boer
//
// Created on : 13 februari 2016, 20:27
//-----------------------------------------------------------------------------------

#include <OwlMySql.h>
#include <iostream>

using namespace owl;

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
    OwlMySql db;
    if (db.connect("localhost", "root", "", "klavertroef"))
    {
        std::cout << "Connected\n";
        //auto pstmt = db.prepare("INSERT INTO articles (id, description, prijs) VALUES (?, ?, ?)");
        //if (pstmt)
        //{
        //    pstmt->setString(1, "ART01");
        //    pstmt->setString(2, "Hamer");
        //    pstmt->setDouble(3, 14.95);
        //    pstmt->executeUpdate();
        //}
    }
    std::cout << "End\n";
    db.close();

}

int OwlTestApp4()
{
    OwlTest4 app;
	return 0;
}