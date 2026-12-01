#include <iostream>
#include <string>
#include <queue>
using namespace std;

// ==========================================
// PART 1: BST for Product Inventory (by ID)
// ==========================================
struct Product {
    int id;
    string name;
    int quantity;
    Product* left;
    Product* right;

    Product(int i, string n, int q) {
        id = i;
        name = n;
        quantity = q;
        left = right = nullptr;
    }
};

// 1. Insert Product into BST
Product* insertProduct(Product* root, int id, string name, int qty) {
    if (root == nullptr) {
        return new Product(id, name, qty);
    }
    if (id < root->id) {
        root->left = insertProduct(root->left, id, name, qty);
    } else if (id > root->id) {
        root->right = insertProduct(root->right, id, name, qty);
    } else {
        cout << "Product ID " << id << " already exists!\n";
    }
    return root;
}

// 2. Search Product by ID
Product* searchProduct(Product* root, int id) {
    if (root == nullptr || root->id == id) {
        return root;
    }
    if (id < root->id) {
        return searchProduct(root->left, id);
    }
    return searchProduct(root->right, id);
}

// Helper: Find product with smallest ID (for deletion)
Product* findMin(Product* root) {
    while (root->left != nullptr) {
        root = root->left;
    }
    return root;
}

// 3. Delete Product from BST
Product* deleteProduct(Product* root, int id) {
    if (root == nullptr) return nullptr;

    if (id < root->id) {
        root->left = deleteProduct(root->left, id);
    } else if (id > root->id) {
        root->right = deleteProduct(root->right, id);
    } else {
        // Case 1: 0 or 1 child
        if (root->left == nullptr) {
            Product* temp = root->right;
            delete root;
            return temp;
        } else if (root->right == nullptr) {
            Product* temp = root->left;
            delete root;
            return temp;
        }
        // Case 2: 2 children
        Product* temp = findMin(root->right);
        root->id = temp->id;
        root->name = temp->name;
        root->quantity = temp->quantity;
        root->right = deleteProduct(root->right, temp->id);
    }
    return root;
}

// --- Tree Traversals for Inventory Reports ---

void printProduct(Product* p) {
    cout << "[ID:" << p->id << " | " << p->name << " | Qty:" << p->quantity << "]  ";
}

// Preorder (Root -> Left -> Right)
void preorder(Product* root) {
    if (root == nullptr) return;
    printProduct(root);
    preorder(root->left);
    preorder(root->right);
}

// Inorder (Left -> Root -> Right) -> Sorted by Product ID
void inorder(Product* root) {
    if (root == nullptr) return;
    inorder(root->left);
    printProduct(root);
    inorder(root->right);
}

// Postorder (Left -> Right -> Root)
void postorder(Product* root) {
    if (root == nullptr) return;
    postorder(root->left);
    postorder(root->right);
    printProduct(root);
}

// Level-Order (Breadth-First using Queue)
void levelOrder(Product* root) {
    if (root == nullptr) return;
    queue<Product*> q;
    q.push(root);

    while (!q.empty()) {
        Product* curr = q.front();
        q.pop();
        printProduct(curr);

        if (curr->left != nullptr) q.push(curr->left);
        if (curr->right != nullptr) q.push(curr->right);
    }
}

// ==========================================
// PART 2: Binary Max-Heap for Restocking
// ==========================================
struct RestockRequest {
    int productId;
    string productName;
    int urgency; // Higher number = More urgent
};

class MaxHeap {
    RestockRequest heap[50];
    int size;

public:
    MaxHeap() {
        size = 0;
    }

    // Add urgent restocking request (Heapify Up)
    void addRequest(int id, string name, int urgency) {
        if (size == 50) {
            cout << "Restock queue is full!\n";
            return;
        }
        int i = size;
        heap[i] = {id, name, urgency};
        size++;

        while (i > 0 && heap[(i - 1) / 2].urgency < heap[i].urgency) {
            swap(heap[i], heap[(i - 1) / 2]);
            i = (i - 1) / 2;
        }
        cout << "Restock request added for '" << name << "' (Urgency: " << urgency << ").\n";
    }

    // Process most urgent restocking request (Heapify Down)
    void processUrgentRequest() {
        if (size == 0) {
            cout << "No pending restocking requests.\n";
            return;
        }
        cout << "Processing Most Urgent Restock: " << heap[0].productName
             << " (ID: " << heap[0].productId
             << ", Urgency: " << heap[0].urgency << ")\n";

        heap[0] = heap[size - 1];
        size--;

        int i = 0;
        while (true) {
            int left = 2 * i + 1;
            int right = 2 * i + 2;
            int largest = i;

            if (left < size && heap[left].urgency > heap[largest].urgency)
                largest = left;
            if (right < size && heap[right].urgency > heap[largest].urgency)
                largest = right;

            if (largest != i) {
                swap(heap[i], heap[largest]);
                i = largest;
            } else {
                break;
            }
        }
    }

    // Display all pending restocking requests
    void displayRequests() {
        if (size == 0) {
            cout << "No pending restocking requests.\n";
            return;
        }
        cout << "Pending Restocking Requests (Heap Order):\n";
        for (int i = 0; i < size; i++) {
            cout << "- " << heap[i].productName
                 << " (ID: " << heap[i].productId
                 << ", Urgency: " << heap[i].urgency << ")\n";
        }
    }
};

// ==========================================
// PART 3: Menu-Driven Main Function
// ==========================================
int main() {
    Product* root = nullptr;
    MaxHeap restockQueue;
    int choice, id, qty, urgency;
    string name;

    do {
        cout << "\n=== SMART WAREHOUSE INVENTORY SYSTEM ===\n";
        cout << "1. Add Product (BST Insert)\n";
        cout << "2. Search Product (BST Search)\n";
        cout << "3. Delete Product (BST Delete)\n";
        cout << "4. Generate Inventory Reports (All 4 Traversals)\n";
        cout << "5. Add Urgent Restock Request (Heap Insert)\n";
        cout << "6. Process Most Urgent Restock (Heap Extract)\n";
        cout << "7. Display Restock Requests (Heap)\n";
        cout << "0. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                cout << "Enter Product ID: ";
                cin >> id;
                cout << "Enter Product Name (single word): ";
                cin >> name;
                cout << "Enter Stock Quantity: ";
                cin >> qty;
                root = insertProduct(root, id, name, qty);
                break;

            case 2:
                cout << "Enter Product ID to search: ";
                cin >> id;
                if (Product* p = searchProduct(root, id)) {
                    cout << "Found -> ID: " << p->id << ", Name: " << p->name
                         << ", Quantity: " << p->quantity << "\n";
                } else {
                    cout << "Product not found!\n";
                }
                break;

            case 3:
                cout << "Enter Product ID to delete: ";
                cin >> id;
                root = deleteProduct(root, id);
                cout << "Delete operation completed.\n";
                break;

            case 4:
                if (root == nullptr) {
                    cout << "Inventory is empty.\n";
                } else {
                    cout << "\nPreorder:    "; preorder(root);
                    cout << "\nInorder:     "; inorder(root);
                    cout << "\nPostorder:   "; postorder(root);
                    cout << "\nLevel-Order: "; levelOrder(root);
                    cout << "\n";
                }
                break;

            case 5:
                cout << "Enter Product ID: ";
                cin >> id;
                cout << "Enter Product Name (single word): ";
                cin >> name;
                cout << "Enter Urgency Level (1-10, higher = more urgent): ";
                cin >> urgency;
                restockQueue.addRequest(id, name, urgency);
                break;

            case 6:
                restockQueue.processUrgentRequest();
                break;

            case 7:
                restockQueue.displayRequests();
                break;

            case 0:
                cout << "Exiting inventory system...\n";
                break;

            default:
                cout << "Invalid choice! Try again.\n";
        }
    } while (choice != 0);

    return 0;
}