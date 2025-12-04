#include "dsa.h"
#include "Command.h" 

Stack::~Stack() {
    while (!isEmpty()) {
        ICommand* cmd = pop();
        delete cmd;
    }
}

// BST Operations

// A utility function to create a new BST node
TreeNode* newNode(Container c) {
    TreeNode* temp = new TreeNode;
    temp->data = c;
    temp->left = temp->right = nullptr;
    return temp;
}

// Function to insert a new node with given key in BST
TreeNode* insertRec(TreeNode* node, Container c) {
    /* If the tree is empty, return a new node */
    if (node == nullptr) return newNode(c);

    /* Otherwise, recur down the tree */
    if (c.barcode < node->data.barcode)
        node->left = insertRec(node->left, c);
    else if (c.barcode > node->data.barcode)
        node->right = insertRec(node->right, c);
    else {
        // If barcode already exists, update the existing node
        node->data = c;
    }

    /* return the (unchanged) node pointer */
    return node;
}

// Function to search a given barcode in BST
TreeNode* searchRec(TreeNode* node, std::string barcode) {
    // Base Cases: root is null or barcode is present at root
    if (node == nullptr || node->data.barcode == barcode)
        return node;

    // Value is greater than root's barcode
    if (node->data.barcode < barcode)
        return searchRec(node->right, barcode);

    // Value is smaller than root's barcode
    return searchRec(node->left, barcode);
}

// Function to find the minimum value node in a BST
TreeNode* minValueNode(TreeNode* node) {
    TreeNode* current = node;

    /* loop down to find the leftmost leaf */
    while (current && current->left != nullptr)
        current = current->left;

    return current;
}

// Function to delete the node with given barcode in BST
TreeNode* deleteRec(TreeNode* root, std::string barcode) {
    // base case
    if (root == nullptr) return root;

    // If the barcode to be deleted is smaller than the root's barcode,
    // then it lies in left subtree
    if (barcode < root->data.barcode)
        root->left = deleteRec(root->left, barcode);

    // If the barcode to be deleted is greater than the root's barcode,
    // then it lies in right subtree
    else if (barcode > root->data.barcode)
        root->right = deleteRec(root->right, barcode);

    // if barcode is same as root's barcode, then This is the node to be deleted
    else {
        // node with only one child or no child
        if (root->left == nullptr) {
            TreeNode* temp = root->right;
            delete root;
            return temp;
        } else if (root->right == nullptr) {
            TreeNode* temp = root->left;
            delete root;
            return temp;
        }

        // node with two children: Get the inorder successor (smallest
        // in the right subtree)
        TreeNode* temp = minValueNode(root->right);

        // Copy the inorder successor's content to this node
        root->data = temp->data;

        // Delete the inorder successor
        root->right = deleteRec(root->right, temp->data.barcode);
    }
    return root;
}

// Function to get all containers in the BST (Inorder traversal)
void getAllRec(TreeNode* node, std::vector<Container>& list) {
    if (node != nullptr) {
        getAllRec(node->left, list);
        list.push_back(node->data);
        getAllRec(node->right, list);
    }
}