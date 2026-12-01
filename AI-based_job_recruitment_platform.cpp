#include <iostream>
#include <string>
#include <queue>
using namespace std;

// ==========================================
// PART 1: BST for Candidate Records (by ID)
// ==========================================
struct Candidate {
    int id;
    string name;
    int skillScore;
    int interviewScore;
    Candidate* left;
    Candidate* right;

    Candidate(int i, string n, int s, int iv) {
        id = i;
        name = n;
        skillScore = s;
        interviewScore = iv;
        left = right = nullptr;
    }

    int totalScore() const {
        return skillScore + interviewScore;
    }
};

// 1. Add Candidate to BST
Candidate* insertCandidate(Candidate* root, int id, string name, int skill, int interview) {
    if (root == nullptr) {
        return new Candidate(id, name, skill, interview);
    }
    if (id < root->id) {
        root->left = insertCandidate(root->left, id, name, skill, interview);
    } else if (id > root->id) {
        root->right = insertCandidate(root->right, id, name, skill, interview);
    } else {
        cout << "Candidate ID " << id << " already exists!\n";
    }
    return root;
}

// 2. Search Candidate by ID
Candidate* searchCandidate(Candidate* root, int id) {
    if (root == nullptr || root->id == id) {
        return root;
    }
    if (id < root->id) {
        return searchCandidate(root->left, id);
    }
    return searchCandidate(root->right, id);
}

// 3. Update Candidate Record
void updateCandidate(Candidate* root, int id) {
    Candidate* target = searchCandidate(root, id);
    if (target == nullptr) {
        cout << "Candidate ID " << id << " not found!\n";
        return;
    }
    cout << "Updating Candidate: " << target->name << " (ID: " << target->id << ")\n";
    cout << "Enter new Name (single word): ";
    cin >> target->name;
    cout << "Enter new Skill Score (0-100): ";
    cin >> target->skillScore;
    cout << "Enter new Interview Score (0-100): ";
    cin >> target->interviewScore;
    cout << "Record updated successfully.\n";
}

// Helper: Find node with smallest ID (for deletion)
Candidate* findMin(Candidate* root) {
    while (root->left != nullptr) {
        root = root->left;
    }
    return root;
}

// 4. Remove Candidate from BST
Candidate* deleteCandidate(Candidate* root, int id) {
    if (root == nullptr) return nullptr;

    if (id < root->id) {
        root->left = deleteCandidate(root->left, id);
    } else if (id > root->id) {
        root->right = deleteCandidate(root->right, id);
    } else {
        // Case 1: 0 or 1 child
        if (root->left == nullptr) {
            Candidate* temp = root->right;
            delete root;
            return temp;
        } else if (root->right == nullptr) {
            Candidate* temp = root->left;
            delete root;
            return temp;
        }
        // Case 2: 2 children
        Candidate* temp = findMin(root->right);
        root->id = temp->id;
        root->name = temp->name;
        root->skillScore = temp->skillScore;
        root->interviewScore = temp->interviewScore;
        root->right = deleteCandidate(root->right, temp->id);
    }
    return root;
}

// --- Tree Traversals for Candidate Reports ---

void printInfo(Candidate* c) {
    cout << "[ID:" << c->id << " | " << c->name
         << " | Score:" << c->totalScore() << "]  ";
}

// Preorder (Root -> Left -> Right)
void preorder(Candidate* root) {
    if (root == nullptr) return;
    printInfo(root);
    preorder(root->left);
    preorder(root->right);
}

// Inorder (Left -> Root -> Right) -> Sorted by Candidate ID
void inorder(Candidate* root) {
    if (root == nullptr) return;
    inorder(root->left);
    printInfo(root);
    inorder(root->right);
}

// Postorder (Left -> Right -> Root)
void postorder(Candidate* root) {
    if (root == nullptr) return;
    postorder(root->left);
    postorder(root->right);
    printInfo(root);
}

// Level-Order (Breadth-First using Queue)
void levelOrder(Candidate* root) {
    if (root == nullptr) return;
    queue<Candidate*> q;
    q.push(root);

    while (!q.empty()) {
        Candidate* curr = q.front();
        q.pop();
        printInfo(curr);

        if (curr->left != nullptr) q.push(curr->left);
        if (curr->right != nullptr) q.push(curr->right);
    }
}

// ==========================================
// PART 2: Binary Max-Heap for Ranking
// ==========================================
struct RankEntry {
    int id;
    string name;
    int totalScore;
};

class MaxHeap {
    RankEntry heap[50];
    int size;

public:
    MaxHeap() {
        size = 0;
    }

    void clear() {
        size = 0;
    }

    // Insert into Max-Heap (Heapify Up)
    void insert(int id, string name, int score) {
        if (size == 50) return;
        int i = size;
        heap[i] = {id, name, score};
        size++;

        while (i > 0 && heap[(i - 1) / 2].totalScore < heap[i].totalScore) {
            swap(heap[i], heap[(i - 1) / 2]);
            i = (i - 1) / 2;
        }
    }

    // Load all candidates from BST into Heap
    void buildFromBST(Candidate* root) {
        if (root == nullptr) return;
        insert(root->id, root->name, root->totalScore());
        buildFromBST(root->left);
        buildFromBST(root->right);
    }

    // Extract highest-ranked candidate (Heapify Down)
    RankEntry extractMax() {
        RankEntry top = heap[0];
        heap[0] = heap[size - 1];
        size--;

        int i = 0;
        while (true) {
            int left = 2 * i + 1;
            int right = 2 * i + 2;
            int largest = i;

            if (left < size && heap[left].totalScore > heap[largest].totalScore)
                largest = left;
            if (right < size && heap[right].totalScore > heap[largest].totalScore)
                largest = right;

            if (largest != i) {
                swap(heap[i], heap[largest]);
                i = largest;
            } else {
                break;
            }
        }
        return top;
    }

    // Display candidates ranked from highest to lowest score
    void displayRankedList(Candidate* root) {
        clear();
        buildFromBST(root);

        if (size == 0) {
            cout << "No candidates available to rank.\n";
            return;
        }

        cout << "\n--- CANDIDATE RANKING (Best to Least Suitable) ---\n";
        int rank = 1;
        while (size > 0) {
            RankEntry top = extractMax();
            cout << "Rank " << rank++ << ": " << top.name
                 << " (ID: " << top.id << ") - Combined Score: " << top.totalScore << "\n";
        }
    }
};

// ==========================================
// PART 3: Menu-Driven Main Function
// ==========================================
int main() {
    Candidate* root = nullptr;
    MaxHeap ranker;
    int choice, id, skill, interview;
    string name;

    do {
        cout << "\n=== AI-BASED JOB RECRUITMENT PLATFORM ===\n";
        cout << "1. Add Candidate (BST Insert)\n";
        cout << "2. Update Candidate (BST Update)\n";
        cout << "3. Remove Candidate (BST Delete)\n";
        cout << "4. Search Candidate (BST Search)\n";
        cout << "5. Generate Candidate Reports (All 4 Traversals)\n";
        cout << "6. Rank Candidates by Score (Binary Max-Heap)\n";
        cout << "0. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                cout << "Enter Candidate ID: ";
                cin >> id;
                cout << "Enter Name (single word): ";
                cin >> name;
                cout << "Enter Skill Score (0-100): ";
                cin >> skill;
                cout << "Enter Interview Score (0-100): ";
                cin >> interview;
                root = insertCandidate(root, id, name, skill, interview);
                break;

            case 2:
                cout << "Enter Candidate ID to update: ";
                cin >> id;
                updateCandidate(root, id);
                break;

            case 3:
                cout << "Enter Candidate ID to remove: ";
                cin >> id;
                root = deleteCandidate(root, id);
                cout << "Remove operation completed.\n";
                break;

            case 4:
                cout << "Enter Candidate ID to search: ";
                cin >> id;
                if (Candidate* c = searchCandidate(root, id)) {
                    cout << "Found -> ID: " << c->id << ", Name: " << c->name
                         << ", Skill: " << c->skillScore
                         << ", Interview: " << c->interviewScore
                         << ", Total: " << c->totalScore() << "\n";
                } else {
                    cout << "Candidate not found!\n";
                }
                break;

            case 5:
                if (root == nullptr) {
                    cout << "No candidate records found.\n";
                } else {
                    cout << "\nPreorder:    "; preorder(root);
                    cout << "\nInorder:     "; inorder(root);
                    cout << "\nPostorder:   "; postorder(root);
                    cout << "\nLevel-Order: "; levelOrder(root);
                    cout << "\n";
                }
                break;

            case 6:
                ranker.displayRankedList(root);
                break;

            case 0:
                cout << "Exiting platform...\n";
                break;

            default:
                cout << "Invalid choice! Try again.\n";
        }
    } while (choice != 0);

    return 0;
}