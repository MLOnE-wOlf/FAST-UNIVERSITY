#include <iostream>
#include <queue>
using namespace std;

// Each node stores a value and links to its left and right children.
class Node {
public:
    int data;
    Node* left;
    Node* right;

    Node(int value) {
        data = value;
        left = nullptr;
        right = nullptr;
    }
};

class BST {
    // The treeRoot points to the first node in the tree.
    Node* treeRoot;

    // Inserts a value in the correct position and returns the subtree root.
    Node* insertNode(Node* root, int value) {
        if (root == nullptr)
            return new Node(value);

        if (value < root->data)
            root->left = insertNode(root->left, value);
        else
            root->right = insertNode(root->right, value);

        return root;
    }

    // Searches the subtree by following the BST ordering.
    bool searchNode(Node* root, int value) {
        if (root == nullptr)
            return false;
        if (root->data == value)
            return true;
        if (value < root->data)
            return searchNode(root->left, value);
        return searchNode(root->right, value);
    }

    // The smallest value is the leftmost node in a subtree.
    Node* minimumNode(Node* root) {
        while (root != nullptr && root->left != nullptr)
            root = root->left;
        return root;
    }

    // The largest value is the rightmost node in a subtree.
    Node* maximumNode(Node* root) {
        while (root != nullptr && root->right != nullptr)
            root = root->right;
        return root;
    }

    // Removes a value and returns the updated root of this subtree.
    Node* deleteNode(Node* root, int value, bool& removed) {
        if (root == nullptr)
            return nullptr;

        if (value < root->data) {
            root->left = deleteNode(root->left, value, removed);
        } else if (value > root->data) {
            root->right = deleteNode(root->right, value, removed);
        } else {
            removed = true;

            if (root->left == nullptr) {
                Node* rightChild = root->right;
                delete root;
                return rightChild;
            }
            if (root->right == nullptr) {
                Node* leftChild = root->left;
                delete root;
                return leftChild;
            }

            // If there are two children, replace this value with its
            // inorder successor, then remove the successor node.
            Node* successor = minimumNode(root->right);
            root->data = successor->data;
            bool successorRemoved = false;
            root->right = deleteNode(root->right, successor->data, successorRemoved);
        }

        return root;
    }

    // Inorder visits left, node, right; in a BST this prints sorted values.
    void printInorder(Node* root) {
        if (root == nullptr)
            return;
        printInorder(root->left);
        cout << root->data << " ";
        printInorder(root->right);
    }

    // Preorder visits node, left, right.
    void printPreorder(Node* root) {
        if (root == nullptr)
            return;
        cout << root->data << " ";
        printPreorder(root->left);
        printPreorder(root->right);
    }

    // Postorder visits left, right, node.
    void printPostorder(Node* root) {
        if (root == nullptr)
            return;
        printPostorder(root->left);
        printPostorder(root->right);
        cout << root->data << " ";
    }

    // Returns the number of nodes on the longest path from this node to a leaf.
    int treeHeight(Node* root) {
        if (root == nullptr)
            return 0;
        int leftHeight = treeHeight(root->left);
        int rightHeight = treeHeight(root->right);
        return 1 + (leftHeight > rightHeight ? leftHeight : rightHeight);
    }

    // Counts this node and all nodes in its left and right subtrees.
    int countNodes(Node* root) {
        if (root == nullptr)
            return 0;
        return 1 + countNodes(root->left) + countNodes(root->right);
    }

    // Frees every node in postorder so children are deleted before parents.
    void deleteTree(Node* root) {
        if (root == nullptr)
            return;
        deleteTree(root->left);
        deleteTree(root->right);
        delete root;
    }

public:
    // Start with an empty tree.
    BST() {
        treeRoot = nullptr;
    }

    // Release all dynamically allocated nodes when the tree is destroyed.
    ~BST() {
        deleteTree(treeRoot);
    }

    // Add a value, updating root in case the tree was empty.
    void insert(int value) {
        treeRoot = insertNode(treeRoot, value);
    }

    // Return whether the value exists in the tree.
    bool search(int value) {
        return searchNode(treeRoot, value);
    }

    // An empty tree has no root node.
    bool isEmpty() {
        return treeRoot == nullptr;
    }

    // Remove a value and report whether it was present.
    bool remove(int value) {
        bool removed = false;
        treeRoot = deleteNode(treeRoot, value, removed);
        return removed;
    }

    // Delete every node and reset the tree to an empty state.
    void clear() {
        deleteTree(treeRoot);
        treeRoot = nullptr;
    }

    // Print values in ascending order.
    void inorder() {
        printInorder(treeRoot);
        cout << endl;
    }

    // Print the root before its left and right subtrees.
    void preorder() {
        printPreorder(treeRoot);
        cout << endl;
    }

    // Print the left and right subtrees before the root.
    void postorder() {
        printPostorder(treeRoot);
        cout << endl;
    }

    // Visit nodes one level at a time, from left to right.
    void levelOrder() {
        if (treeRoot == nullptr) {
            cout << "Tree is empty" << endl;
            return;
        }

        // A queue keeps track of which node to visit next.
        queue<Node*> nodes;
        nodes.push(treeRoot);
        while (!nodes.empty()) {
            Node* root = nodes.front();
            nodes.pop();
            cout << root->data << " ";

            if (root->left != nullptr)
                nodes.push(root->left);
            if (root->right != nullptr)
                nodes.push(root->right);
        }
        cout << endl;
    }

    // Find and print the smallest value in the tree.
    void printMinimum() {
        Node* minimum = minimumNode(treeRoot);
        if (minimum == nullptr)
            cout << "Tree is empty" << endl;
        else
            cout << "Minimum: " << minimum->data << endl;
    }

    // Find and print the largest value in the tree.
    void printMaximum() {
        Node* maximum = maximumNode(treeRoot);
        if (maximum == nullptr)
            cout << "Tree is empty" << endl;
        else
            cout << "Maximum: " << maximum->data << endl;
    }

    // Print the tree height, measured here as the number of levels.
    void printHeight() {
        cout << "Height: " << treeHeight(treeRoot) << endl;
    }

    // Print how many nodes are in the tree.
    void printNodeCount() {
        cout << "Number of nodes: " << countNodes(treeRoot) << endl;
    }
};

int main() {
    BST tree;
    int choice;
    int value;

    // Keep showing the menu until the user chooses to exit.
    do {
        cout << "\n1. Insert\n"
             << "2. Search\n"
             << "3. Delete\n"
             << "4. Inorder traversal\n"
             << "5. Preorder traversal\n"
             << "6. Postorder traversal\n"
             << "7. Level-order traversal\n"
             << "8. Find minimum\n"
             << "9. Find maximum\n"
             << "10. Find height\n"
             << "11. Count nodes\n"
             << "12. Check if empty\n"
             << "13. Clear tree\n"
             << "0. Exit\n"
             << "Choose an operation: ";
        cin >> choice;

        // Run the operation selected by the user.
        switch (choice) {
        case 1:
            cout << "Enter value: ";
            cin >> value;
            tree.insert(value);
            break;
        case 2:
            cout << "Enter value to search: ";
            cin >> value;
            cout << (tree.search(value) ? "Value found" : "Value not found") << endl;
            break;
        case 3:
            cout << "Enter value to delete: ";
            cin >> value;
            cout << (tree.remove(value) ? "Value deleted" : "Value not found") << endl;
            break;
        case 4:
            cout << "Inorder: ";
            tree.inorder();
            break;
        case 5:
            cout << "Preorder: ";
            tree.preorder();
            break;
        case 6:
            cout << "Postorder: ";
            tree.postorder();
            break;
        case 7:
            cout << "Level order: ";
            tree.levelOrder();
            break;
        case 8:
            tree.printMinimum();
            break;
        case 9:
            tree.printMaximum();
            break;
        case 10:
            tree.printHeight();
            break;
        case 11:
            tree.printNodeCount();
            break;
        case 12:
            cout << (tree.isEmpty() ? "Tree is empty" : "Tree is not empty") << endl;
            break;
        case 13:
            tree.clear();
            cout << "Tree cleared" << endl;
            break;
        case 0:
            cout << "Exiting" << endl;
            break;
        default:
            cout << "Invalid choice" << endl;
        }
    } while (choice != 0);

    return 0;
}
