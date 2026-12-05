
#include <iostream>
using namespace std;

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

class BinaryTree {
public:
    Node* root;

    BinaryTree() {
        root = nullptr;
    }

    // Count total nodes
    int countNodes(Node* root) {
        if (root == nullptr)
            return 0;

        return 1 + countNodes(root->left)
                 + countNodes(root->right);
    }

    // Insert node at a given position
    void insertAtPosition(Node* root, int val, int pos, int& count) {
        if (root == nullptr)
            return;

        count++;

        if (count == pos) {
            if (root->left == nullptr) {
                root->left = new Node(val);
                return;
            }

            if (root->right == nullptr) {
                root->right = new Node(val);
                return;
            }
        }

        insertAtPosition(root->left, val, pos, count);

        if (count < pos)
            insertAtPosition(root->right, val, pos, count);
    }

    // Insert function
    void insert(int val) {
        if (root == nullptr) {
            root = new Node(val);
            return;
        }

        int count = 0;
        int pos = countNodes(root) + 1;

        insertAtPosition(root, val, pos, count);
    }

    // Preorder: Root Left Right
    void preorder(Node* root) {
        if (root == nullptr)
            return;

        cout << root->data << " ";
        preorder(root->left);
        preorder(root->right);
    }

    // Inorder: Left Root Right
    void inorder(Node* root) {
        if (root == nullptr)
            return;

        inorder(root->left);
        cout << root->data << " ";
        inorder(root->right);
    }

    // Postorder: Left Right Root
    void postorder(Node* root) {
        if (root == nullptr)
            return;

        postorder(root->left);
        postorder(root->right);
        cout << root->data << " ";
    }
};

int main() {
    BinaryTree tree;

    tree.insert(10);
    tree.insert(20);
    tree.insert(30);
    tree.insert(40);
    tree.insert(50);
    tree.insert(60);
    tree.insert(70);

    cout << "Preorder: ";
    tree.preorder(tree.root);

    cout << "\nInorder: ";
    tree.inorder(tree.root);

    cout << "\nPostorder: ";
    tree.postorder(tree.root);

    return 0;
}
