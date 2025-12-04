#include "DatabaseManager.h"
#include <iostream>

DatabaseManager::DatabaseManager(const std::string& host, const std::string& user, const std::string& password, const std::string& dbname)
    : db_host(host), db_user(user), db_password(password), db_name(dbname), driver(nullptr) { // Removed con(nullptr)
    connect();
}

DatabaseManager::~DatabaseManager() {
    disconnect();
}

void DatabaseManager::connect() {
    try {
        driver = get_driver_instance();
        con.reset(driver->connect(db_host, db_user, db_password)); // Use con.reset()
        con->setSchema(db_name);
    } catch (sql::SQLException &e) {
        std::cerr << "SQL Exception in connect(): " << e.what() << std::endl;
    }
}

void DatabaseManager::disconnect() {
    con.reset(); // unique_ptr handles deletion and sets to nullptr
}

int DatabaseManager::executeUpdate(const std::string& query) {
    sql::Statement* stmt = nullptr;
    int affectedRows = 0;
    try {
        stmt = con->createStatement();
        affectedRows = stmt->executeUpdate(query);
    } catch (sql::SQLException &e) {
        std::cerr << "SQL Exception in executeUpdate(string): " << e.what() << std::endl;
    }
    if (stmt) {
        delete stmt;
    }
    return affectedRows;
}

int DatabaseManager::executeUpdate(sql::PreparedStatement* pstmt) {
    int affectedRows = 0;
    try {
        affectedRows = pstmt->executeUpdate();
    } catch (sql::SQLException &e) {
        std::cerr << "SQL Exception in executeUpdate(PreparedStatement): " << e.what() << std::endl;
    }
    return affectedRows;
}

sql::ResultSet* DatabaseManager::executeQuery(const std::string& query) {
    sql::Statement* stmt = nullptr;
    sql::ResultSet* res = nullptr;
    try {
        stmt = con->createStatement();
        res = stmt->executeQuery(query);
    } catch (sql::SQLException &e) {
        std::cerr << "SQL Exception in executeQuery(string): " << e.what() << std::endl;
    }
    return res;
}

sql::ResultSet* DatabaseManager::executeQuery(sql::PreparedStatement* pstmt) {
    sql::ResultSet* res = nullptr;
    try {
        res = pstmt->executeQuery();
    } catch (sql::SQLException &e) {
        std::cerr << "SQL Exception in executeQuery(PreparedStatement): " << e.what() << std::endl;
    }
    return res;
}


sql::PreparedStatement* DatabaseManager::prepareStatement(const std::string& query) {
    sql::PreparedStatement* pstmt = nullptr;
    try {
        pstmt = con->prepareStatement(query);
    } catch (sql::SQLException &e) {
        std::cerr << "SQL Exception in prepareStatement(): " << e.what() << std::endl;
    }
    return pstmt;
}
