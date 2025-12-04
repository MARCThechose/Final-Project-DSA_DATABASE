#include "Command.h"
#include "dsa.h"
#include <iostream>

void AddContainerCommand::execute() {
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

void AddContainerCommand::undo() {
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

void DeleteContainerCommand::execute() {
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

void DeleteContainerCommand::undo() {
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
