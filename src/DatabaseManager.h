#pragma once

#include <string>
#include <mysql_connection.h>
#include <cppconn/driver.h>
#include <cppconn/exception.h>
#include <cppconn/resultset.h>
#include <cppconn/statement.h>
#include <cppconn/prepared_statement.h>
#include <memory> // Added for std::unique_ptr

class DatabaseManager {
private:
    std::string db_host;
    std::string db_user;
    std::string db_password;
    std::string db_name;

    sql::Driver* driver;
    std::unique_ptr<sql::Connection> con; // Changed to unique_ptr

    void connect();
    void disconnect();

public:
    DatabaseManager(const std::string& host, const std::string& user, const std::string& password, const std::string& dbname);
    ~DatabaseManager();

    int executeUpdate(const std::string& query);
    int executeUpdate(sql::PreparedStatement* pstmt);

    sql::ResultSet* executeQuery(const std::string& query);
    sql::ResultSet* executeQuery(sql::PreparedStatement* pstmt);
  
    sql::PreparedStatement* prepareStatement(const std::string& query);
};