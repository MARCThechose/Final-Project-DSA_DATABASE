#pragma once

#include "InventoryData.h"
#include <vector> // Required for std::vector in getAllRec
#include <string> // Required for std::string

// Forward declaration for Container (defined in InventoryData.h)
// This is already included via InventoryData.h, but explicit for clarity if needed elsewhere.

struct TreeNode {
    Container data;
    TreeNode* left = nullptr;
    TreeNode* right = nullptr;
};

// BST Helper Functions
// These functions operate on TreeNode and Container types.
// They are placed here as they are fundamental data structure operations.

TreeNode* insertRec(TreeNode* node, Container c);
TreeNode* searchRec(TreeNode* node, std::string barcode);
TreeNode* minValueNode(TreeNode* node);
TreeNode* deleteRec(TreeNode* root, std::string barcode);
void getAllRec(TreeNode* node, std::vector<Container>& list);

struct StackNode {
    ActionRecord data;
    StackNode* next;
};

class Stack {
private:
    StackNode* topNode;

public:
    Stack() : topNode(nullptr) {}

    ~Stack() {
        while (!isEmpty()) {
            pop();
        }
    }

    void push(ActionRecord data) {
        StackNode* newNode = new StackNode{data, topNode};
        topNode = newNode;
    }

    void pop() {
        if (isEmpty()) {
            return;
        }
        StackNode* temp = topNode;
        topNode = topNode->next;
        delete temp;
    }

    ActionRecord top() {
        if (isEmpty()) {
            return ActionRecord{};
        }
        return topNode->data;
    }

    bool isEmpty() {
        return topNode == nullptr;
    }
};

// Definitions for BST Helper Functions
inline TreeNode* insertRec(TreeNode* node, Container c) {
    if (node == nullptr) {
        return new TreeNode{c};
    }
    if (c.barcode < node->data.barcode)
        node->left = insertRec(node->left, c);
    else if (c.barcode > node->data.barcode)
        node->right = insertRec(node->right, c);
    return node;
}

inline TreeNode* searchRec(TreeNode* node, std::string barcode) {
    if (node == nullptr || node->data.barcode == barcode)
        return node;
    if (barcode < node->data.barcode)
        return searchRec(node->left, barcode);
    return searchRec(node->right, barcode);
}

inline TreeNode* minValueNode(TreeNode* node) {
    TreeNode* current = node;
    while (current && current->left != nullptr)
        current = current->left;
    return current;
}

inline TreeNode* deleteRec(TreeNode* root, std::string barcode) {
    if (root == nullptr) return root;

    if (barcode < root->data.barcode) {
        root->left = deleteRec(root->left, barcode);
    }
    else if (barcode > root->data.barcode) {
        root->right = deleteRec(root->right, barcode);
    }
    else {
        if (root->left == nullptr) {
            TreeNode* temp = root->right;
            delete root;
            return temp;
        }
        else if (root->right == nullptr) {
            TreeNode* temp = root->left;
            delete root;
            return temp;
        }

        TreeNode* temp = minValueNode(root->right);
        root->data = temp->data;
        root->right = deleteRec(root->right, temp->data.barcode);
    }
    return root;
}

inline void getAllRec(TreeNode* node, std::vector<Container>& list) {
    if (node != nullptr) {
        getAllRec(node->left, list);
        list.push_back(node->data);
        getAllRec(node->right, list);
    }
}