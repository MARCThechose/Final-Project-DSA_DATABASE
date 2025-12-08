#include "InventoryManager.h"
#include <vector>
#include <algorithm>
#include <cctype>
#include <queue> 
#include "DatabaseManager.h"
#include "Command.h"


TreeNode* insertRec(TreeNode* node, Container c) 
{
    if (node == nullptr) {
        return new TreeNode{c};
    }
    if (c.barcode < node->data.barcode) {
        node->left = insertRec(node->left, c);
    } else if (c.barcode > node->data.barcode) {
        node->right = insertRec(node->right, c);
    }
    return node;
}

void getAllRec(TreeNode* node, std::vector<Container>& list) 
{
    if (node != nullptr) {
        getAllRec(node->left, list);
        list.push_back(node->data);
        getAllRec(node->right, list);
    }
}

TreeNode* searchRec(TreeNode* node, std::string barcode) 
{
    if (node == nullptr || node->data.barcode == barcode) return node;
    if (barcode < node->data.barcode) return searchRec(node->left, barcode);
    return searchRec(node->right, barcode);
}

TreeNode* minValueNode(TreeNode* node) {
    TreeNode* current = node;
    while (current && current->left != nullptr) {
        current = current->left;
    }
    return current;
}

TreeNode* deleteRec(TreeNode* root, std::string barcode) {
    if (root == nullptr) return root;

    if (barcode < root->data.barcode) {
        root->left = deleteRec(root->left, barcode);
    } else if (barcode > root->data.barcode) {
        root->right = deleteRec(root->right, barcode);
    } else {
        if (root->left == nullptr) {
            TreeNode* temp = root->right;
            delete root;
            return temp;
        } else if (root->right == nullptr) {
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

void InventoryManager::buildTree() {
    sql::PreparedStatement* pstmt = nullptr;
    sql::ResultSet* res = nullptr;
    try {
        pstmt = db_manager->prepareStatement(
            "SELECT barcode, origin, contents, arrival_month, arrival_year FROM containers WHERE user_id = ? ORDER BY barcode");
        pstmt->setInt(1, user_id);
        res = db_manager->executeQuery(pstmt);
        while (res->next()) {
            Container c = {
                res->getString("barcode"),
                res->getString("origin"),
                res->getString("contents"),
                res->getInt("arrival_month"),
                res->getInt("arrival_year")
            };
            this->root = insertRec(this->root, c);
        }
    } catch (sql::SQLException &e) {
        std::cerr << "SQL Exception in buildTree(): " << e.what() << std::endl;
    }
    if (res) delete res;
    if (pstmt) delete pstmt;
}

InventoryManager::InventoryManager(DatabaseManager* db_manager, int user_id)
    : db_manager(db_manager), user_id(user_id), root(nullptr) {
    buildTree();
}

void deleteTree(TreeNode* node) {
    if (node == nullptr) return;
    deleteTree(node->left);
    deleteTree(node->right);
    delete node;
}

InventoryManager::~InventoryManager() {
    deleteTree(root);
}

void InventoryManager::addContainer(Container c) {
    ICommand* command = new AddContainerCommand(db_manager, user_id, &root, c);
    command->execute();
    undoStack.push(command);
    // Clear redo stack on new action
    while(!redoStack.isEmpty()) {
        delete redoStack.top();
        redoStack.pop();
    }
}

void InventoryManager::deleteContainer(string barcode) {
    Container containerToDelete = searchContainer(barcode);
    if (containerToDelete.barcode == "") return; // Not found

    ICommand* command = new DeleteContainerCommand(db_manager, user_id, &root, containerToDelete);
    command->execute();
    undoStack.push(command);
    // Clear redo stack on new action
    while(!redoStack.isEmpty()) {
        delete redoStack.top();
        redoStack.pop();
    }
}

Container InventoryManager::searchContainer(string barcode) {
    TreeNode* resultNode = searchRec(this->root, barcode);
    if (resultNode) {
        return resultNode->data;
    }
    // Return an empty container if not found
    return Container{"", "", "", 0, 0};
}

void InventoryManager::updateContainer(string barcode, string newOrigin, string newContents, int newArrivalMonth, int newArrivalYear) {
    sql::PreparedStatement* pstmt = nullptr;
    try {
        pstmt = db_manager->prepareStatement(
            "UPDATE containers SET origin = ?, contents = ?, arrival_month = ?, arrival_year = ? WHERE barcode = ? AND user_id = ?");
        pstmt->setString(1, newOrigin);
        pstmt->setString(2, newContents);
        pstmt->setInt(3, newArrivalMonth);
        pstmt->setInt(4, newArrivalYear);
        pstmt->setString(5, barcode);
        pstmt->setInt(6, user_id);
        int affectedRows = db_manager->executeUpdate(pstmt);
        
        if (affectedRows > 0) {
            // Update BST cache by deleting old and inserting new
            Container updatedContainer = {barcode, newOrigin, newContents, newArrivalMonth, newArrivalYear};
            this->root = deleteRec(this->root, barcode);
            this->root = insertRec(this->root, updatedContainer);
        }

    } catch (sql::SQLException &e) {
        std::cerr << "SQL Exception in updateContainer(): " << e.what() << std::endl;
    }
    if (pstmt) delete pstmt;
}

vector<Container> InventoryManager::getAllContainers() {
    vector<Container> allContainers;
    getAllRec(this->root, allContainers);
    return allContainers;
}

vector<Container> InventoryManager::bfsSearch(const string& query) {
    vector<Container> results;
    if (this->root == nullptr) {
        return results;
    }

    std::queue<TreeNode*> q;
    q.push(this->root);

    std::string lowerQuery = query;
    std::transform(lowerQuery.begin(), lowerQuery.end(), lowerQuery.begin(),
                   [](unsigned char c){ return std::tolower(c); });

    while (!q.empty()) {
        TreeNode* current = q.front();
        q.pop();

        string barcode = current->data.barcode;
        string origin = current->data.origin;
        string contents = current->data.contents;
        std::transform(barcode.begin(), barcode.end(), barcode.begin(), ::tolower);
        std::transform(origin.begin(), origin.end(), origin.begin(), ::tolower);
        std::transform(contents.begin(), contents.end(), contents.begin(), ::tolower);

        if (barcode.find(lowerQuery) != string::npos ||
            origin.find(lowerQuery) != string::npos ||
            contents.find(lowerQuery) != string::npos) 
        {
            results.push_back(current->data);
        }

        if (current->left != nullptr) {
            q.push(current->left);
        }
        if (current->right != nullptr) {
            q.push(current->right);
        }
    }
    return results;
}

// Stubs for Undo/Redo
void InventoryManager::undoLastAction() {
    if (undoStack.isEmpty()) {
        std::cout << "Nothing to undo." << std::endl;
        return;
    }
    ICommand* command = undoStack.top();
    undoStack.pop();
    command->undo();
    redoStack.push(command);
    std::cout << "Undo action performed." << std::endl;
}

void InventoryManager::redoLastAction() {
    if (redoStack.isEmpty()) {
        std::cout << "Nothing to redo." << std::endl;
        return;
    }
    ICommand* command = redoStack.top();
    redoStack.pop();
    command->redo();
    undoStack.push(command);
    std::cout << "Redo action performed." << std::endl;
}
