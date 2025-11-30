#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include "dsa.h"
#include "InventoryData.h"

using namespace std;

class InventoryManager {
private:
    TreeNode* root = nullptr;
    Stack history;
    string currentUser; // New member to store the current username
    string dataFilePath; // New member to store the user-specific data file path

    // Helper function to generate user-specific data file path
    string getUserDataFilePath(const string& username) {
        return username + ".cvm";
    }

public:
    // Constructor now takes a username
    InventoryManager(const string& username) : currentUser(username) {
        dataFilePath = getUserDataFilePath(username);
        loadFromFile(); // Load user-specific data on construction
    }
    
    // Destructor to clean up the tree (important for memory management)
    ~InventoryManager() {
        // Implement tree cleanup here
        // For simplicity, we're not fully implementing a recursive delete for TreeNode yet.
        // This will lead to memory leaks if not properly handled later.
    }

    void addContainer(Container c) {
        root = insertRec(root, c);

        history.push({ ActionType::ADDED, c });
        saveToFile();
    }

    void deleteContainer(string barcode) {
        // 1. Check if it exists first
        Container* c = searchContainer(barcode);
        if (!c) {
            std::cout << "Error: Container not found for deletion." << std::endl;
            return;
        }

        // 2. Add to history for Undo
        history.push({ ActionType::REMOVED, *c });

        // 3. Perform recursive delete
        root = deleteRec(root, barcode);

        // 4. SAVE TO FILE IMMEDIATELY
        saveToFile();
        
        std::cout << "Successfully deleted: " << barcode << std::endl;
    }

    Container* searchContainer(string barcode) {
        TreeNode* result = searchRec(root, barcode);
        if (result) return &result->data;
        return nullptr;
    }

    void updateContainer(string barcode, string newOrigin, string newContents, int newArrivalMonth, int newArrivalYear) {
        Container* container_to_update = searchContainer(barcode);
        if (container_to_update) {
            container_to_update->origin = newOrigin;
            container_to_update->contents = newContents;
            container_to_update->arrivalMonth = newArrivalMonth;
            container_to_update->arrivalYear = newArrivalYear;
            saveToFile();
        }
    }


    void undoLastAction() {
        if (history.isEmpty()) return;

        ActionRecord last = history.top();
        history.pop();

        if (last.type == ActionType::ADDED) {
            root = deleteRec(root, last.data.barcode);
            saveToFile();
        }
        else if (last.type == ActionType::REMOVED) {
            root = insertRec(root, last.data); // Corrected to use root for insert
            saveToFile();
        }
    }

    vector<Container> getAllContainers() {
        vector<Container> list;
        getAllRec(root, list);
        return list;
    }

    void saveToFile() {
        ofstream file(dataFilePath); // Use user-specific data file path
        vector<Container> all = getAllContainers();
        for (const auto& c : all) {
            file << c.barcode << "|" << c.origin << "|" << c.contents << "|" << c.arrivalMonth << "|" << c.arrivalYear << endl;
        }
        file.close();
    }

    void loadFromFile() {
        ifstream file(dataFilePath); // Use user-specific data file path
        if (!file.is_open()) return; // If file doesn't exist, start with empty inventory
        string line;
        while (getline(file, line)) {
            stringstream ss(line);
            string barcode, origin, contents, arrivalMonthStr, arrivalYearStr;
            int arrivalMonth, arrivalYear;
            getline(ss, barcode, '|');
            getline(ss, origin, '|');
            getline(ss, contents, '|');
            getline(ss, arrivalMonthStr, '|');
            getline(ss, arrivalYearStr, '|');
            arrivalMonth = stoi(arrivalMonthStr);
            arrivalYear = stoi(arrivalYearStr);
            Container c{barcode, origin, contents, arrivalMonth, arrivalYear};
            root = insertRec(root, c);
        }
        file.close();
    }
};