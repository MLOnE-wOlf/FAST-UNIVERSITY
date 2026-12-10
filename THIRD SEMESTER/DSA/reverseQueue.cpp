#include<iostream>
using namespace std;

struct Node{
    int data;
    Node * next;
    Node(int val=0){
        data=val;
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

    void push(int value){
        Node * newNode=new Node(value);
        newNode->next=top;
        top=newNode;
    }

    int pop(){
        if(isEmpty()){
            cout<<"Stack underflow";
            return -1;
        }
        int value=top->data;
        Node * temp=top;
        top=top->next;
        delete temp;
        return value;
    }

};

class Queue{
    Stack s;
    int val;
    Node * front, * rear;

    public:
    Queue(){
        val=0;
        front=NULL;
        rear=NULL;

    }

    bool isEmpty(){
        return front==NULL;
    }

    void enqueue(){
        cout<<"\n Enter the value to be inserted into the queue: ";
        cin>>val;
        Node * newNode=new Node(val);
        if(isEmpty()){
            front=rear=newNode;
            return;
        }
        rear->next=newNode;
        rear=newNode;
    }

    void dequeue(){
        if(isEmpty()){
            cout<<"Queue underflow, cannot delete any value from the queue";
            return;
        }
        cout<<"\n The deleted value is: "<<front->data;
        Node * temp=front;
        front=front->next;
        delete temp;

        if(front==NULL){
            rear=NULL;
        }
    }

    void peek(){
        if(isEmpty()){
            cout<<"Queue is empty, cannot peek any value from the queue";
            return;
        }
        cout<<"\n The front value of the queue is: "<<front->data;
    }

    void reverseQueue(){
        if(isEmpty()){
            cout<<"Queue is empty, cannot reverse the queue";
            return;
        }

        // Push every queue value onto the stack.
        Node * current=front;
        while(current!=NULL){
            s.push(current->data);
            current=current->next;
        }

        // Pop in LIFO order to reverse the values. Pop values from the stack into the queue
        Node * temp=front;
        while(temp!=NULL){
            temp->data=s.pop();
            temp=temp->next;
        }
        return;
    }
};


int main(){
    Queue q;
    int choice;

    while(true){
        cout<<"\n===== Queue Operations =====\n";
        cout<<"1. Enqueue\n";
        cout<<"2. Dequeue\n";
        cout<<"3. Peek\n";
        cout<<"4. Reverse Queue\n";
        cout<<"5. Exit\n";
        cout<<"Enter your choice: ";
        cin>>choice;

        switch(choice){
            case 1:
                q.enqueue();
                break;
            case 2:
                q.dequeue();
                break;
            case 3:
                q.peek();
                break;
            case 4:
                q.reverseQueue();
                cout<<"\n Queue reversed successfully.";
                break;
            case 5:
                cout<<"\n Exiting...";
                return 0;
            default:
                cout<<"\n Invalid choice, please try again.";
        }
    }
}
