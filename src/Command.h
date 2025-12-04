#pragma once

#include "InventoryData.h"
#include "DatabaseManager.h"
#include "dsa.h" // Required for insertRec and deleteRec
#include <iostream> // Required for std::cerr

// Forward declaration for TreeNode
struct TreeNode;

// Abstract base class for commands
class ICommand {
public:
    virtual ~ICommand() {}
    virtual void execute() = 0;
    virtual void undo() = 0;
    virtual void redo() {
        execute();
    }
};

// Concrete command for adding a container
class AddContainerCommand : public ICommand {
private:
    DatabaseManager* db_manager;
    int user_id;
    TreeNode** root; // Pointer to the root pointer
    Container container;
public:
    AddContainerCommand(DatabaseManager* db, int uid, TreeNode** r, Container c) 
        : db_manager(db), user_id(uid), root(r), container(c) {}

    void execute() override {
        // To execute an add, we add the container to DB and BST
        sql::PreparedStatement* pstmt = nullptr;
        try {
            pstmt = db_manager->prepareStatement("INSERT INTO containers (barcode, origin, contents, arrival_month, arrival_year, user_id) VALUES (?, ?, ?, ?, ?, ?)");
            pstmt->setString(1, container.barcode);
            pstmt->setString(2, container.origin);
            pstmt->setString(3, container.contents);
            pstmt->setInt(4, container.arrivalMonth);
            pstmt->setInt(5, container.arrivalYear);
            pstmt->setInt(6, user_id);
            db_manager->executeUpdate(pstmt);
            delete pstmt;
            *root = insertRec(*root, container);
        } catch (sql::SQLException &e) {
            std::cerr << "SQL Exception in AddContainerCommand::execute(): " << e.what() << std::endl;
            if(pstmt) delete pstmt;
        }
    }
    void undo() override {
        // To undo an add, we delete the container from DB and BST
        sql::PreparedStatement* pstmt = nullptr;
        try {
            pstmt = db_manager->prepareStatement("DELETE FROM containers WHERE barcode = ? AND user_id = ?");
            pstmt->setString(1, container.barcode);
            pstmt->setInt(2, user_id);
            db_manager->executeUpdate(pstmt);
            delete pstmt;
            *root = deleteRec(*root, container.barcode);
        } catch (sql::SQLException &e) {
            std::cerr << "SQL Exception in AddContainerCommand::undo(): " << e.what() << std::endl;
            if(pstmt) delete pstmt;
        }
    }
};

// Concrete command for deleting a container
class DeleteContainerCommand : public ICommand {
private:
    DatabaseManager* db_manager;
    int user_id;
    TreeNode** root; // Pointer to the root pointer
    Container container;
public:
    DeleteContainerCommand(DatabaseManager* db, int uid, TreeNode** r, Container c) 
        : db_manager(db), user_id(uid), root(r), container(c) {}

    void execute() override {
        // To execute a delete, we delete the container from DB and BST
        sql::PreparedStatement* pstmt = nullptr;
        try {
            pstmt = db_manager->prepareStatement("DELETE FROM containers WHERE barcode = ? AND user_id = ?");
            pstmt->setString(1, container.barcode);
            pstmt->setInt(2, user_id);
            db_manager->executeUpdate(pstmt);
            delete pstmt;
            *root = deleteRec(*root, container.barcode);
        } catch (sql::SQLException &e) {
            std::cerr << "SQL Exception in DeleteContainerCommand::execute(): " << e.what() << std::endl;
            if(pstmt) delete pstmt;
        }
    }
    void undo() override {
        // To undo a delete, we add the container back to DB and BST
        sql::PreparedStatement* pstmt = nullptr;
        try {
            pstmt = db_manager->prepareStatement("INSERT INTO containers (barcode, origin, contents, arrival_month, arrival_year, user_id) VALUES (?, ?, ?, ?, ?, ?)");
            pstmt->setString(1, container.barcode);
            pstmt->setString(2, container.origin);
            pstmt->setString(3, container.contents);
            pstmt->setInt(4, container.arrivalMonth);
            pstmt->setInt(5, container.arrivalYear);
            pstmt->setInt(6, user_id);
            db_manager->executeUpdate(pstmt);
            delete pstmt;
            *root = insertRec(*root, container);
        } catch (sql::SQLException &e) {
            std::cerr << "SQL Exception in DeleteContainerCommand::undo(): " << e.what() << std::endl;
            if(pstmt) delete pstmt;
        }
    }
};

