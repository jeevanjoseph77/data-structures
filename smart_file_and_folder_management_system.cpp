#include <iostream>
#include <string>
#include <queue>
using namespace std;

// ==========================================
// PART 1: BST for Files & Folders Directory
// ==========================================
struct Node {
    string name;
    string type; // "File" or "Folder"
    Node* left;
    Node* right;

    Node(string n, string t) {
        name = n;
        type = t;
        left = right = nullptr;
    }
};

// Create / Insert a File or Folder into BST
Node* insertNode(Node* root, string name, string type) {
    if (root == nullptr) {
        return new Node(name, type);
    }
    if (name < root->name) {
        root->left = insertNode(root->left, name, type);
    } else if (name > root->name) {
        root->right = insertNode(root->right, name, type);
    } else {
        cout << "Entry with name '" << name << "' already exists!\n";
    }
    return root;
}

// Search for a File or Folder
Node* searchNode(Node* root, string name) {
    if (root == nullptr || root->name == name) {
        return root;
    }
    if (name < root->name) {
        return searchNode(root->left, name);
    }
    return searchNode(root->right, name);
}

// Helper function to find the smallest node (used in deletion)
Node* findMin(Node* root) {
    while (root->left != nullptr) {
        root = root->left;
    }
    return root;
}

// Delete a File or Folder from BST
Node* deleteNode(Node* root, string name) {
    if (root == nullptr) return nullptr;

    if (name < root->name) {
        root->left = deleteNode(root->left, name);
    } else if (name > root->name) {
        root->right = deleteNode(root->right, name);
    } else {
        // Case 1: No child or 1 child
        if (root->left == nullptr) {
            Node* temp = root->right;
            delete root;
            return temp;
        } else if (root->right == nullptr) {
            Node* temp = root->left;
            delete root;
            return temp;
        }
        // Case 2: Two children
        Node* temp = findMin(root->right);
        root->name = temp->name;
        root->type = temp->type;
        root->right = deleteNode(root->right, temp->name);
    }
    return root;
}

// --- Tree Traversals ---

// 1. Preorder Traversal (Root -> Left -> Right)
void preorder(Node* root) {
    if (root == nullptr) return;
    cout << root->name << " [" << root->