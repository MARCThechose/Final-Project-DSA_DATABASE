#pragma once

#include "InventoryData.h"
#include "DatabaseManager.h"

struct TreeNode;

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

    void execute() override;
    void undo() override;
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

    void execute() override;
    void undo() override;
};
