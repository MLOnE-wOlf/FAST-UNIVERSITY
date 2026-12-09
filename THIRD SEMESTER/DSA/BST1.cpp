
#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* left;
    Node* right;
};

// Create a new node
Node* createNode(int val) {
    Node* newNode = new Node;

    newNode->data = val;
    newNode->left = nullptr;
    newNode->right = nullptr;

    return newNode;
}

// Insert a value
Node* insert(Node* root, int val) {
    if (root == nullptr) {
        return createNode(val);
    }

    if (val < root->data) {
        root->left = insert(root->left, val);
    }
    else if (val > root->data) {
        root->right = insert(root->right, val);
    }
    else {
        cout << "Duplicate values are not allowed.\n";
    }

    return root;
}

// Search for a value
bool search(Node* root, int val) {
    if (root == nullptr) {
        return false;
    }

    if (root->data == val) {
        return true;
    }

    if (val < root->data) {
        return search(root->left, val);
    }
    else {
        return search(root->right, val);
    }
}

// Find minimum value in a subtree
Node* findMin(Node* root) {
    while (root != nullptr && root->left != nullptr) {
        root = root->left;
    }

    return root;
}

// Find maximum value in a subtree
Node* findMax(Node* root) {
    while (root != nullptr && root->right != nullptr) {
        root = root->right;
    }

    return root;
}

// Delete a value
Node* deleteNode(Node* root, int val) {
    if (root == nullptr) {
        cout << "Value not found.\n";
        return nullptr;
    }

    if (val < root->data) {
        root->left = deleteNode(root->left, val);
    }
    else if (val > root->data) {
        root->right = deleteNode(root->right, val);
    }
    else {
        // Case 1: No children (leaf node)
        if (root->left == nullptr &&
            root->right == nullptr) {

            delete root;
            return nullptr;
        }

        // Case 2: Only right child
        else if (root->left == nullptr) {
            Node* temp = root->right;
            delete root;
            return temp;
        }

        // Case 2: Only left child
        else if (root->right == nullptr) {
            Node* temp = root->left;
            delete root;
            return temp;
        }

        // Case 3: Two children
        else {
            Node* temp = findMin(root->right);

            root->data = temp->data;

            root->right = deleteNode(root->right, temp->data);
        }
    }

    return root;
}

// Inorder: Left, Root, Right
void inorder(Node* root) {
    if (root == nullptr) {
        return;
    }

    inorder(root->left);
    cout << root->data << " ";
    inorder(root->right);
}

// Preorder: Root, Left, Right
void preorder(Node* root) {
    if (root == nullptr) {
        return;
    }

    cout << root->data << " ";
    preorder(root->left);
    preorder(root->right);
}

// Postorder: Left, Right, Root
void postorder(Node* root) {
    if (root == nullptr) {
        return;
    }

    postorder(root->left);
    postorder(root->right);
    cout << root->data << " ";
}

// Count total nodes
int countNodes(Node* root) {
    if (root == nullptr) {
        return 0;
    }

    return 1 + countNodes(root->left)
             + countNodes(root->right);
}

// Calculate height of tree
int height(Node* root) {
    if (root == nullptr) {
        return 0;
    }

    int leftHeight = height(root->left);
    int rightHeight = height(root->right);

    return 1 + max(leftHeight, rightHeight);
}

// Delete entire tree
void deleteTree(Node* root) {
    if (root == nullptr) {
        return;
    }

    deleteTree(root->left);
    deleteTree(root->right);

    delete root;
}

int main() {
    Node* root = nullptr;
    int choice, val;

    do {
        cout << "\n\n===== BINARY SEARCH TREE =====\n";
        cout << "1. Insert\n";
        cout << "2. Search\n";
        cout << "3. Delete\n";
        cout << "4. Inorder Traversal\n";
        cout << "5. Preorder Traversal\n";
        cout << "6. Postorder Traversal\n";
        cout << "7. Find Minimum\n";
        cout << "8. Find Maximum\n";
        cout << "9. Count Nodes\n";
        cout << "10. Find Height\n";
        cout << "11. Exit\n";

        cout << "\nEnter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                cout << "Enter value to insert: ";
                cin >> val;
                root = insert(root, val);
                break;

            case 2:
                cout << "Enter value to search: ";
                cin >> val;

                if (search(root, val)) {
                    cout << "Value found!";
                }
                else {
                    cout << "Value not found!";
                }
                break;

            case 3:
                cout << "Enter value to delete: ";
                cin >> val;
                root = deleteNode(root, val);
                break;

            case 4:
                cout << "Inorder: ";
                inorder(root);
                break;

            case 5:
                cout << "Preorder: ";
                preorder(root);
                break;

            case 6:
                cout << "Postorder: ";
                postorder(root);
                break;

            case 7: {
                Node* temp = findMin(root);

                if (temp == nullptr) {
                    cout << "Tree is empty.";
                }
                else {
                    cout << "Minimum value: " << temp->data;
                }
                break;
            }

            case 8: {
                Node* temp = findMax(root);

                if (temp == nullptr) {
                    cout << "Tree is empty.";
                }
                else {
                    cout << "Maximum value: " << temp->data;
                }
                break;
            }

            case 9:
                cout << "Total nodes: " << countNodes(root);
                break;

            case 10:
                cout << "Tree height: " << height(root);
                break;

            case 11:
                deleteTree(root);
                root = nullptr;
                cout << "Program ended.";
                break;

            default:
                cout << "Invalid choice!";
        }

    } while (choice != 11);

    return 0;
}
