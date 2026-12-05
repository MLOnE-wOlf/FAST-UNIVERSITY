#include<iostream>
using namespace std;

class Node{
    public:
    int data;
    Node * left, * right;
    Node(int val):data (val), left(nullptr),right(nullptr){

    }
};

class buildTree{
    public:
    Node* buildTreeFromPreorder(int preorder[], int size, int& idx){
        if (idx >= size){
            return nullptr;
        }

        int value = preorder[idx++];
        if (value == -1){
            return nullptr;
        }

        Node* root = new Node(value);
        root->left = buildTreeFromPreorder(preorder, size, idx);
        root->right = buildTreeFromPreorder(preorder, size, idx);
        return root;
    }
};


void kthLevel(Node * root, int k){
    if(root==nullptr){
        return;
    }
    if(k==1){
        cout<<root->data<<" ";
        return;
    }
    kthLevel(root->left, k-1);
    kthLevel(root->right, k-1);
}

int main(){
    int preorder[] = {1, 2, 4, -1, -1, 5, -1, -1, 3, -1, 6, -1, -1};
    int size = sizeof(preorder)/sizeof(preorder[0]);
    int idx = 0;
    buildTree builder;
    Node* root = builder.buildTreeFromPreorder(preorder, size, idx);

    int k = 3; // Example: Get the nodes at level 3
    cout << "Nodes at level " << k << ": ";
    kthLevel(root, k);
    cout << endl;

    return 0;
}