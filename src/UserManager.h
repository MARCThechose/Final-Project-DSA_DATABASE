#pragma once

#include <vector>
#include <string>
#include <fstream>
#include <sstream>
#include <iostream>
#include <filesystem>
#include "InventoryData.h"
#include "DatabaseManager.h" // Added

using namespace std;

enum DeleteUserStatus {
    DeleteSuccess,
    DeleteUserNotFound,
    DeleteCannotDeleteAdmin,
    DeleteCannotDeleteSelf
};

class UserManager {
private:
    DatabaseManager* db_manager;
  
public:
    UserManager(DatabaseManager* db_manager) : db_manager(db_manager) {
        // loadUsersFromFile(); // Removed call, data now from DB
    }

    bool authenticateUser(const string& username, const string& password) {
        sql::PreparedStatement* pstmt = nullptr;
        sql::ResultSet* res = nullptr;
        bool authenticated = false;
        try {
            pstmt = db_manager->prepareStatement("SELECT id FROM users WHERE username = ? AND password_hash = ?");
            pstmt->setString(1, username);
            pstmt->setString(2, password); // For now, plain password. Will be hashed later.
            res = db_manager->executeQuery(pstmt);
            if (res->next()) {
                authenticated = true;
            }
        } catch (sql::SQLException &e) {
            std::cerr << "SQL Exception in authenticateUser(): " << e.what() << std::endl;
        }
        if (res) delete res;
        if (pstmt) delete pstmt;
        return authenticated;
    }


    bool addUser(const string& username, const string& password) {
        sql::PreparedStatement* pstmt = nullptr;
        sql::ResultSet* res = nullptr;
        try {
            // Check if user already exists
            pstmt = db_manager->prepareStatement("SELECT id FROM users WHERE username = ?");
            pstmt->setString(1, username);
            res = db_manager->executeQuery(pstmt);
            if (res->next()) {
                // User already exists
                delete res;
                delete pstmt;
                return false;
            }

            delete res;
            res = nullptr;
            delete pstmt;
            pstmt = nullptr;

            pstmt = db_manager->prepareStatement("INSERT INTO users (username, password_hash) VALUES (?, ?)");
            pstmt->setString(1, username);
            pstmt->setString(2, password); 
            db_manager->executeUpdate(pstmt);
            delete pstmt;
            pstmt = nullptr;

        } catch (sql::SQLException &e) {
            std::cerr << "SQL Exception in addUser(): " << e.what() << std::endl;
            if (res) delete res;
            if (pstmt) delete pstmt;
            return false;
        }
        return true;
    }


    DeleteUserStatus deleteUser(const string& username, const string& currentLoggedInUsername) {
        std::cout << "Attempting to delete user: " << username << std::endl;

        if (username == currentLoggedInUsername) {
            std::cout << "Cannot delete currently logged-in user." << std::endl;
            return DeleteCannotDeleteSelf;
        }
        if (username == "admin") {
            std::cout << "Cannot delete admin user." << std::endl;
            return DeleteCannotDeleteAdmin;
        }

        sql::PreparedStatement* pstmt = nullptr;
        sql::ResultSet* res = nullptr;
        try {

            pstmt = db_manager->prepareStatement("SELECT id FROM users WHERE username = ?");
            pstmt->setString(1, username);
            res = db_manager->executeQuery(pstmt);
            if (!res->next()) {
                std::cout << "User " << username << " not found." << std::endl;
                delete res;
                delete pstmt;
                return DeleteUserNotFound;
            }

            delete res;
            res = nullptr;
            delete pstmt;
            pstmt = nullptr;

            pstmt = db_manager->prepareStatement("DELETE FROM users WHERE username = ?");
            pstmt->setString(1, username);
            db_manager->executeUpdate(pstmt);
            delete pstmt;
            pstmt = nullptr;
            std::cout << "User " << username << " deleted successfully." << std::endl;

        } catch (sql::SQLException &e) {
            std::cerr << "SQL Exception in deleteUser(): " << e.what() << std::endl;
            if (res) delete res;
            if (pstmt) delete pstmt;
            return DeleteUserNotFound; 
        }
        return DeleteSuccess;
    }


    vector<User> getAllUsers() {
        vector<User> allUsers;
        sql::ResultSet* res = nullptr;
        sql::PreparedStatement* pstmt = nullptr;
        try {
            pstmt = db_manager->prepareStatement("SELECT username FROM users");
            res = db_manager->executeQuery(pstmt);
            while (res->next()) {
                allUsers.push_back({res->getString("username"), ""}); 
            }
        } catch (sql::SQLException &e) {
            std::cerr << "SQL Exception in getAllUsers(): " << e.what() << std::endl;
        }
        if (res) delete res;
        if (pstmt) delete pstmt;
        return allUsers;
    }

};
