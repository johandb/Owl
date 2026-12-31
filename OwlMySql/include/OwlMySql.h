//-----------------------------------------------------------------------------------
// Program    : OwlMySql.h
//
// Doel       : Interface for OwlMySql class
//
// Author     : Johan den Boer
//-----------------------------------------------------------------------------------

#ifndef OWL_MYSQL_H
#define OWL_MYSQL_H

#include <mysql/jdbc.h>
#include <memory>
#include <string>
#include <vector>

namespace owl
{
    using MySqlRow = std::vector<std::string>;
    using MySqlTable = std::vector<MySqlRow>;

    class OwlMySql
    {
    public:
        OwlMySql();
        ~OwlMySql();

        OwlMySql(const OwlMySql&) = delete;
        OwlMySql& operator=(const OwlMySql&) = delete;

        bool connect(const std::string& host,
            const std::string& user,
            const std::string& password,
            const std::string& database,
            unsigned int port = 3306);

        void close();
        bool isConnected() const;

        // Voor INSERT, UPDATE, DELETE, CREATE TABLE
        bool execute(const std::string& sql);

        // Voor SELECT-queries
        MySqlTable query(const std::string& sql);

        // Maakt een PreparedStatement aan voor veilige queries met '?' placeholders
        std::unique_ptr<sql::PreparedStatement> prepare(const std::string& sql);

        std::string getLastError() const { return last_error_; }

    private:
        sql::mysql::MySQL_Driver* driver_ = nullptr;
        std::unique_ptr<sql::Connection> conn_;
        std::string last_error_;
    };
}

#endif // OWL_MYSQL_H
