//-----------------------------------------------------------------------------------
// Program    : OwlMySql.cpp
//
// Doel       : Implementation for OwlMySql class
//
// Author     : Johan den Boer
//-----------------------------------------------------------------------------------

#include "OwlMySql.h"

using namespace owl;

//-----------------------------------------------------------------------------------
OwlMySql::OwlMySql()
{
}

//-----------------------------------------------------------------------------------
OwlMySql::~OwlMySql()
{
    close();
}

//-----------------------------------------------------------------------------------
bool OwlMySql::connect(const std::string& host,
    const std::string& user,
    const std::string& password,
    const std::string& database,
    unsigned int port)
{
    close();
    last_error_.clear();

    try
    {
        driver_ = sql::mysql::get_mysql_driver_instance();
        std::string url = "tcp://" + host + ":" + std::to_string(port);

        conn_.reset(driver_->connect(url, user, password));
        if (!database.empty())
        {
            conn_->setSchema(database);
        }
        return true;
    }
    catch (const sql::SQLException& e)
    {
        last_error_ = e.what();
        conn_.reset();
        return false;
    }
}

//-----------------------------------------------------------------------------------
void OwlMySql::close()
{
    if (conn_)
    {
        try
        {
            if (!conn_->isClosed())
            {
                conn_->close();
            }
        }
        catch (...) {}
        conn_.reset();
    }
}

//-----------------------------------------------------------------------------------
bool OwlMySql::isConnected() const
{
    if (!conn_)
    {
        return false;
    }
    try
    {
        return !conn_->isClosed();
    }
    catch (...)
    {
        return false;
    }
}

//-----------------------------------------------------------------------------------
bool OwlMySql::execute(const std::string& sql)
{
    last_error_.clear();
    if (!isConnected())
    {
        last_error_ = "Geen actieve MySQL-verbinding.";
        return false;
    }

    try
    {
        std::unique_ptr<sql::Statement> stmt(conn_->createStatement());
        stmt->execute(sql);
        return true;
    }
    catch (const sql::SQLException& e)
    {
        last_error_ = e.what();
        return false;
    }
}

//-----------------------------------------------------------------------------------
MySqlTable OwlMySql::query(const std::string& sql)
{
    MySqlTable table;
    last_error_.clear();

    if (!isConnected())
    {
        last_error_ = "Geen actieve MySQL-verbinding.";
        return table;
    }

    try
    {
        std::unique_ptr<sql::Statement> stmt(conn_->createStatement());
        std::unique_ptr<sql::ResultSet> res(stmt->executeQuery(sql));

        sql::ResultSetMetaData* meta = res->getMetaData();
        unsigned int numCols = meta->getColumnCount();

        while (res->next())
        {
            MySqlRow row;
            row.reserve(numCols);
            for (unsigned int i = 1; i <= numCols; ++i) // Let op: JDBC kolommen tellen vanaf 1!
            {
                row.push_back(res->isNull(i) ? "" : res->getString(i));
            }
            table.push_back(std::move(row));
        }
    }
    catch (const sql::SQLException& e)
    {
        last_error_ = e.what();
    }

    return table;
}

//-----------------------------------------------------------------------------------
std::unique_ptr<sql::PreparedStatement> OwlMySql::prepare(const std::string& sql)
{
    last_error_.clear();
    if (!isConnected())
    {
        last_error_ = "Geen actieve MySQL-verbinding.";
        return nullptr;
    }

    try
    {
        return std::unique_ptr<sql::PreparedStatement>(conn_->prepareStatement(sql));
    }
    catch (const sql::SQLException& e)
    {
        last_error_ = e.what();
        return nullptr;
    }
}
