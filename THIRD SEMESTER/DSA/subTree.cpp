#include<iostream>
using namespace std;


class Node{
    public:
    Node *left, *right;
    int data;
    Node(int val): left(nullptr), right(nullptr), data(val){}
};
//check identical trees

bool isIdentical(Node * root1, Node * root2){
    if(root1== nullptr && root2== nullptr){
        return true;
    }
    if(root1== nullptr || root2== nullptr){
        return false;
    }
    return (root1->data==root2->data) && isIdentical(root1->left, root2->left) && isIdentical(root1->right, root2->right);
}

//building trees preorder
Node * buildTree(int preorder[], int& idx){
    idx++;
    if(preorder[idx]==-1){
        return nullptr;
    }
    Node *root=new Node(preorder[idx]);
    root->left=buildTree(preorder, idx);
    root->right=buildTree(preorder, idx);
    return root;
}
//subtree checking
bool isSubTree(Node * root, Node * subRoot){
    if(root== nullptr || subRoot== nullptr){
        return root==subRoot;

    }

    if(root->data== subRoot->data){
        if(isIdentical(root, subRoot)){
            return true;
        }
    }
    return isSubTree(root->left, subRoot) || isSubTree(root->right, subRoot);
}


int main(){
    int preorder1[]={1,2,4,-1,-1,5,-1,-1,3,-1,-1};
    int preorder2[]={2,4,-1,-1,5,-1,-1};
    int idx1=-1;
    int idx2=-1;
    Node * root=buildTree(preorder1, idx1);
    Node * subRoot=buildTree(preorder2, idx2);
    if(isSubTree(root, subRoot)){
        cout<<"Subtree"<<endl;
    }else{
        cout<<"Not a subtree"<<endl;
    }
    return 0;
}