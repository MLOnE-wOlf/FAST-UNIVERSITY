#include<iostream>
using namespace std;

class Stack{
    private:
    struct Node{
        char data;
        Node * next;
    };

    Node * top;

    public:

    Stack(){
        top=nullptr;
    }

    bool isEmpty(){
        return top=NULL;

    }

    void push(int value){
        Node* newNode =new Node;
        newNode->data=value;
        newNode->next=top;
        top=newNode;
    }

    void pop(){
        if(isEmpty()){
            cout<<"Stack is empty, Underflow"<<endl;
            return;
        }

        cout<<"Poped : "<<top->data;
        Node * temp=top;
        top=top->next;
        delete temp;
    }

    int peek(){
        if(isEmpty()){
            cout<<"Underflow"<<endl;
            return -1;
        }
        return top->data;
    }

};


bool isBalanced(string expression){
    Stack s;

    for(int i=0; i<expression.length(); i++){
        char ch=expression[i];

        if(ch=='('|| ch=='{' || ch=='['){
            s.push(ch);
        }
        else if(ch==')' || ch=='}' || ch==']'){
            if(s.isEmpty()){
                return false;
            }
            if (ch == ')' && s.peek() == '(')
                s.pop();

            else if (ch == '}' && s.peek() == '{')
                s.pop();

            else if (ch == ']' && s.peek() == '[')
                s.pop();

            else
                return false;
        }
    }
    return s.isEmpty();

};



int main(){
    string expression;

    cout<<"Enter string: ";
    cin>>expression;

    if(isBalanced(expression)){
        cout<<"Balanced";

    }else{
        cout<<"Unbalanced";
    }



    return 0;
}