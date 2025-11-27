#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <stack>
#include "InventoryData.h"

using namespace std;

class InventoryManager {
private:
    TreeNode* root = nullptr;
    std::stack<ActionRecord> history; // The Stack

    // Recursive helper to add to Tree
    TreeNode* insertRec(TreeNode* node, Container c) {
        if (node == nullptr) {
            return new TreeNode{c};
        }
        if (c.barcode < node->data.barcode)
            node->left = insertRec(node->left, c);
        else if (c.barcode > node->data.barcode)
            node->right = insertRec(node->right, c);
        return node;
    }

    // Recursive helper to search
    TreeNode* searchRec(TreeNode* node, string barcode) {
        if (node == nullptr || node->data.barcode == barcode)
            return node;
        if (barcode < node->data.barcode)
            return searchRec(node->left, barcode);
        return searchRec(node->right, barcode);
    }
    
    // Helper to gather all nodes for display (In-Order Traversal)
    void getAllRec(TreeNode* node, vector<Container>& list) {
        if (node != nullptr) {
            getAllRec(node->left, list);
            list.push_back(node->data);
            getAllRec(node->right, list);
        }
    }

    // NOTE: A full deleteRec function is complex, 
    // for this example, we will focus on the structure.
    
public:
    // --- MAIN FUNCTIONS ---

    void addContainer(Container c) {
        root = insertRec(root, c);
        
        // Add to history stack
        history.push({ ActionType::ADDED, c });
        saveToFile();
    }

    Container* searchContainer(string barcode) {
        TreeNode* result = searchRec(root, barcode);
        if (result) return &result->data;
        return nullptr;
    }

    void undoLastAction() {
        if (history.empty()) return;

        ActionRecord last = history.top();
        history.pop();

        if (last.type == ActionType::ADDED) {
            // Logic to remove 'last.data' from tree
            // (Simulated here for brevity)
            cout << "Undoing Add: " << last.data.barcode << endl;
        }
        else if (last.type == ActionType::REMOVED) {
            // Logic to add 'last.data' back to tree
            insertRec(root, last.data);
        }
    }

    vector<Container> getAllContainers() {
        vector<Container> list;
        getAllRec(root, list);
        return list;
    }

    // --- FILE I/O (.cvm) ---
    void saveToFile() {
        ofstream file("data.cvm");
        vector<Container> all = getAllContainers();
        for (const auto& c : all) {
            file << c.barcode << "|" << c.origin << "|" << c.contents << "|" << c.arrivalDate << endl;
        }
        file.close();
    }

    void loadFromFile() {
        ifstream file("data.cvm");
        if (!file.is_open()) return;
        string line;
        while (getline(file, line)) {
            stringstream ss(line);
            string barcode, origin, contents, arrivalDate;
            getline(ss, barcode, '|');
            getline(ss, origin, '|');
            getline(ss, contents, '|');
            getline(ss, arrivalDate, '|');
            Container c{barcode, origin, contents, arrivalDate};
            root = insertRec(root, c);
        }
        file.close();
    }
};