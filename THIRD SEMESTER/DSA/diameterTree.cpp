#include <algorithm>
#include <iostream>
using namespace std;


class Node{
    public:
    int data;
    Node * left, * right;
    Node(int val):data (val), left(nullptr),right(nullptr){

    }
};

int countHeight(Node* root){
    if (root == nullptr){
        return 0;
    }

    return 1 + max(countHeight(root->left), countHeight(root->right));
}

int diameterTree(Node* root){
    if (root == nullptr){
        return 0;
    }

    int leftDiameter=diameterTree(root->left);
    int rightDiameter=diameterTree(root->right);
    int currentDiameter=countHeight(root->left)+countHeight(root->right);

    return max(leftDiameter, max(rightDiameter, currentDiameter));
}

// Build a tree from preorder values; -1 represents a missing child.
Node* buildTree(const int preorder[], int size, int& idx, bool& valid){
    if (!valid){
        return nullptr;
    }
    if (idx >= size){
        cout << "Error: preorder array is missing a null marker (-1).\n";
        valid = false;
        return nullptr;
    }

    int value = preorder[idx++];
    if (value == -1){
        return nullptr;
    }

    Node* root = new Node(value);
    root->left = buildTree(preorder, size, idx, valid);
    root->right = buildTree(preorder, size, idx, valid);
    return root;
}

int main(){
    // The longest path is 4 -> 2 -> 1 -> 3 -> 6.
    int preorder[] = {
        1, 2, 4, -1, -1, 5, -1, -1, 3, -1, 6, -1, -1
    };
    int size = sizeof(preorder) / sizeof(preorder[0]);
    int idx = 0;
    bool valid = true;
    Node* root = buildTree(preorder, size, idx, valid);

    if (!valid){
        return 1;
    }
    if (idx != size){
        cout << "Error: preorder array contains extra values.\n";
        return 1;
    }

    const int expectedDiameter = 4; // Number of edges on the longest path.
    int actualDiameter = diameterTree(root);
    cout << "Diameter: " << actualDiameter << " edges\n";
    cout << (actualDiameter == expectedDiameter ? "Correct\n" : "Incorrect\n");
    return 0;
}
