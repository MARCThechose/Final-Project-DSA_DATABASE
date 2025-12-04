#pragma once

#include <iostream>
#include <string>
#include <vector>
#include "InventoryData.h"
#include "DatabaseManager.h" 
#include "dsa.h" 
#include "Command.h" 

using namespace std;

class InventoryManager {
private:
    DatabaseManager* db_manager; 
    int user_id; 
    TreeNode* root; 
    Stack undoStack;
    Stack redoStack;

    void buildTree(); 
public:
    InventoryManager(DatabaseManager* db_manager, int user_id); 
    ~InventoryManager();

    void addContainer(Container c);
    void deleteContainer(string barcode);
    Container searchContainer(string barcode); 
    void updateContainer(string barcode, string newOrigin, string newContents, int newArrivalMonth, int newArrivalYear);
    
    void undoLastAction();
    void redoLastAction();

    vector<Container> getAllContainers();
 
    vector<Container> bfsSearch(const string& query);
};