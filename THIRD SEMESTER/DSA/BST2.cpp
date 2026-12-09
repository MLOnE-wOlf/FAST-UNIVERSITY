
#include <iostream>
#include <algorithm>
#include <climits>
using namespace std;

class BST {
private:

    class Node {
    public:
        int data;
        Node* left;
        Node* right;

        Node(int val) {
            data = val;
            left = nullptr;
            right = nullptr;
        }
    };

    Node* root;

    // Insert
    Node* insert(Node* root, int val) {
        if (root == nullptr) {
            return new Node(val);
        }

        if (val < root->data) {
            root->left = insert(root->left, val);
        }
        else if (val > root->data) {
            root->right = insert(root->right, val);
        }
        else {
            cout << "Duplicate values not allowed.\n";
        }

        return root;
    }

    // Search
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

        return search(root->right, val);
    }

    // Find minimum
    Node* findMin(Node* root) {
        if (root == nullptr) {
            return nullptr;
        }

        while (root->left != nullptr) {
            root = root->left;
        }

        return root;
    }

    // Find maximum
    Node* findMax(Node* root) {
        if (root == nullptr) {
            return nullptr;
        }

        while (root->right != nullptr) {
            root = root->right;
        }

        return root;
    }

    // Delete
    Node* deleteNode(Node* root, int val) {
        if (root == nullptr) {
            return nullptr;
        }

        if (val < root->data) {
            root->left = deleteNode(root->left, val);
        }
        else if (val > root->data) {
            root->right = deleteNode(root->right, val);
        }
        else {
            // Case 1: Leaf node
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

                root->right =
                    deleteNode(root->right, temp->data);
            }
        }

        return root;
    }

    // Inorder
    void inorder(Node* root) {
        if (root == nullptr) return;

        inorder(root->left);
        cout << root->data << " ";
        inorder(root->right);
    }

    // Preorder
    void preorder(Node* root) {
        if (root == nullptr) return;

        cout << root->data << " ";
        preorder(root->left);
        preorder(root->right);
    }

    // Postorder
    void postorder(Node* root) {
        if (root == nullptr) return;

        postorder(root->left);
        postorder(root->right);
        cout << root->data << " ";
    }

    // Count total nodes
    int countNodes(Node* root) {
        if (root == nullptr) return 0;

        return 1 + countNodes(root->left)
                 + countNodes(root->right);
    }

    // Count leaf nodes
    int countLeafNodes(Node* root) {
        if (root == nullptr) {
            return 0;
        }

        if (root->left == nullptr &&
            root->right == nullptr) {
            return 1;
        }

        return countLeafNodes(root->left)
             + countLeafNodes(root->right);
    }

    // Maximum depth
    int maxDepth(Node* root) {
        if (root == nullptr) {
            return 0;
        }

        int leftDepth = maxDepth(root->left);
        int rightDepth = maxDepth(root->right);

        return 1 + max(leftDepth, rightDepth);
    }

    // Calculate diameter
    // Diameter is measured in number of nodes
    int calculateDiameter(Node* root) {
        if (root == nullptr) {
            return 0;
        }

        int leftDepth = maxDepth(root->left);
        int rightDepth = maxDepth(root->right);

        int currentDiameter = leftDepth + rightDepth + 1;

        int leftDiameter = calculateDiameter(root->left);
        int rightDiameter = calculateDiameter(root->right);

        return max(currentDiameter,
                   max(leftDiameter, rightDiameter));
    }

    // Validate BST using minimum and maximum limits
    bool validate(Node* root, long long minVal,
                  long long maxVal) {

        if (root == nullptr) {
            return true;
        }

        if (root->data <= minVal ||
            root->data >= maxVal) {
            return false;
        }

        return validate(root->left, minVal, root->data)
            && validate(root->right, root->data, maxVal);
    }

    // Delete entire tree
    void deleteTree(Node* root) {
        if (root == nullptr) return;

        deleteTree(root->left);
        deleteTree(root->right);

        delete root;
    }

public:

    BST() {
        root = nullptr;
    }

    // Public insert
    void insert(int val) {
        root = insert(root, val);
    }

    // Public search
    void search(int val) {
        if (search(root, val))
            cout << "Value found!\n";
        else
            cout << "Value not found!\n";
    }

    // Public delete
    void deleteValue(int val) {
        if (!search(root, val)) {
            cout << "Value not found.\n";
            return;
        }

        root = deleteNode(root, val);
        cout << "Value deleted successfully.\n";
    }

    // Public traversals
    void displayInorder() {
        cout << "Inorder: ";
        inorder(root);
        cout << endl;
    }

    void displayPreorder() {
        cout << "Preorder: ";
        preorder(root);
        cout << endl;
    }

    void displayPostorder() {
        cout << "Postorder: ";
        postorder(root);
        cout << endl;
    }

    // Public minimum
    void displayMin() {
        Node* temp = findMin(root);

        if (temp == nullptr)
            cout << "Tree is empty.\n";
        else
            cout << "Minimum: " << temp->data << endl;
    }

    // Public maximum
    void displayMax() {
        Node* temp = findMax(root);

        if (temp == nullptr)
            cout << "Tree is empty.\n";
        else
            cout << "Maximum: " << temp->data << endl;
    }

    // Public total nodes
    void displayCount() {
        cout << "Total nodes: " << countNodes(root) << endl;
    }

    // Public leaf nodes
    void displayLeafCount() {
        cout << "Leaf nodes: " << countLeafNodes(root) << endl;
    }

    // Public maximum depth
    void displayMaxDepth() {
        cout << "Maximum depth: " << maxDepth(root) << endl;
    }

    // Public diameter
    void displayDiameter() {
        cout << "Diameter: "
             << calculateDiameter(root) << endl;
    }

    // Public validation
    void displayValidation() {
        if (validate(root, LLONG_MIN, LLONG_MAX))
            cout << "Valid BST.\n";
        else
            cout << "Not a valid BST.\n";
    }

    ~BST() {
        deleteTree(root);
        root = nullptr;
    }
};

int main() {
    BST tree;
    int choice, val;

    do {
        cout << "\n===== BINARY SEARCH TREE =====\n";
        cout << "1. Insert\n";
        cout << "2. Search\n";
        cout << "3. Delete\n";
        cout << "4. Inorder\n";
        cout << "5. Preorder\n";
        cout << "6. Postorder\n";
        cout << "7. Find Minimum\n";
        cout << "8. Find Maximum\n";
        cout << "9. Count Total Nodes\n";
        cout << "10. Count Leaf Nodes\n";
        cout << "11. Maximum Depth\n";
        cout << "12. Calculate Diameter\n";
        cout << "13. Validate BST\n";
        cout << "14. Exit\n";

        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                cout << "Enter value: ";
                cin >> val;
                tree.insert(val);
                break;

            case 2:
                cout << "Enter value to search: ";
                cin >> val;
                tree.search(val);
                break;

            case 3:
                cout << "Enter value to delete: ";
                cin >> val;
                tree.deleteValue(val);
                break;

            case 4:
                tree.displayInorder();
                break;

            case 5:
                tree.displayPreorder();
                break;

            case 6:
                tree.displayPostorder();
                break;

            case 7:
                tree.displayMin();
                break;

            case 8:
                tree.displayMax();
                break;

            case 9:
                tree.displayCount();
                break;

            case 10:
                tree.displayLeafCount();
                break;

            case 11:
                tree.displayMaxDepth();
                break;

            case 12:
                tree.displayDiameter();
                break;

            case 13:
                tree.displayValidation();
                break;

            case 14:
                cout << "Program ended.\n";
                break;

            default:
                cout << "Invalid choice!\n";
        }

    } while (choice != 14);

    return 0;
}
