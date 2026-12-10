#include<iostream>
using namespace std;

struct Node{
    int data;
    Node * previous;
    Node * next;
    Node(int val=0){
        data=val;
        previous=NULL;
        next=NULL;          
    }

};

class Stack{
    int val;
    Node * top;



    public:
    Stack(){
        val=0;
        top=NULL;

    }

    bool isEmpty(){
        return top==NULL;
    }

    void push(){
        cout<<"\n Enter the value to be pushed into the stack: ";
        cin>>val;
        Node * newNode=new Node(val);
        newNode->next=top;
        top=newNode;

    }

    void pop(){
        if(isEmpty()){
            cout<<"Stack underflow, cannot pop any value from the stack";
            return;
        }
        cout<<"\n The popped value is: "<<top->data;
        Node * temp=top;
        top=top->next;
        delete temp;

    }

    void peek(){
        if(isEmpty()){
            cout<<"Stack is empty, cannot peek any value from the stack";
            return;
        }
        cout<<"\n The top value of the stack is: "<<top->data;
    }

    void display(){
        if(isEmpty()){
            cout<<"Stack is empty, no value to display";
            return;
        }
        Node * temp=top;
        cout<<"\n The values in the stack are: ";
        while(temp!=NULL){
            cout<<temp->data<<" ";
            temp=temp->next;
        }
    }

    void search(){
        if(isEmpty()){
            cout<<"Stack is empty, cannot search any value from the stack";
            return;
        }
        cout<<"\n Enter the value to be searched in the stack: ";
        cin>>val;
        Node * temp=top;
        int pos=0;
        while(temp!=NULL && temp->data!=val){
            temp=temp->next;
            pos++;
        }
        if(temp==NULL){
            cout<<"Value not found in the stack";
            return;
        }else{
            cout<<"Value found at position: "<<pos;
        }
    }
};

int main(){
    Stack s1;
    int choice;
    while(true){
        cout<<"\n\n 1. Push \n 2. Pop \n 3. Peek \n 4. Display \n 5. Search \n 6. Exit";
        cout<<"\n Enter your choice: ";
        cin>>choice;
        switch(choice){
            case 1:
                s1.push();
                break;
            case 2:
                s1.pop();
                break;
            case 3:
                s1.peek();
                break;
            case 4:
                s1.display();
                break;
            case 5:
                s1.search();
                break;
            case 6:
                cout<<"Exiting...";
                return 0;
            default:
                cout<<"Invalid choice, please try again";
        }
    }
}