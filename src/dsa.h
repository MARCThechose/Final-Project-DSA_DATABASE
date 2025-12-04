#pragma once

#include "InventoryData.h"
#include <vector>
#include <string>
#include <queue> // Using std::queue for simplicity and robustness

// Forward declaration for Command pattern
class ICommand;

// --- Tree Data Structure ---
struct TreeNode {
    Container data;
    TreeNode* left = nullptr;
    TreeNode* right = nullptr;
};

TreeNode* insertRec(TreeNode* node, Container c);
TreeNode* searchRec(TreeNode* node, std::string barcode);
TreeNode* minValueNode(TreeNode* node);
TreeNode* deleteRec(TreeNode* root, std::string barcode);
void getAllRec(TreeNode* node, std::vector<Container>& list);
// Note: A proper BFS implementation will be in InventoryManager, using std::queue.

// --- Stack Data Structure for Undo/Redo ---
struct StackNode {
    ICommand* data; // Changed from ActionRecord to ICommand*
    StackNode* next;
};

class Stack {
private:
    StackNode* topNode;

public:
    Stack() : topNode(nullptr) {}

    ~Stack(); // Declaration only

    void push(ICommand* data) {
        StackNode* newNode = new StackNode{data, topNode};
        topNode = newNode;
    }

    ICommand* pop() {
        if (isEmpty()) {
            return nullptr;
        }
        StackNode* temp = topNode;
        ICommand* command = temp->data;
        topNode = topNode->next;
        delete temp;
        return command;
    }

    ICommand* top() {
        if (isEmpty()) {
            return nullptr;
        }
        return topNode->data;
    }

    bool isEmpty() {
        return topNode == nullptr;
    }
};
