#include <string>
#include <iostream>
#include <fstream>
#include <vector>
#include <stack>

using namespace std;

// 1. Basic Data Object
struct Container {
    string barcode;
    string origin;
    string contents;
    string arrivalDate;
};

// 2. Tree Node (For the Search/Tree functionality)
struct TreeNode {
    Container data;
    TreeNode* left = nullptr;
    TreeNode* right = nullptr;
};

// 3. Stack Object (For History/Undo functionality)
enum ActionType { ADDED, REMOVED };

struct ActionRecord {
    ActionType type;
    Container data; // A copy of the data involved
};