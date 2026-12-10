#include<iostream>
using namespace std;

struct Node{ 
    int data;
    Node * next;
    Node * prev;
    Node(int val=0){
        data=val;
        next=NULL;
        prev=NULL;
    }
};

class Queue{
    
    Node * front, * rear;
    int val;

    public:
    Queue():val(0), front(nullptr), rear(nullptr){

    }

    bool isEmpty(){
        return front==nullptr;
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
        newNode->prev=rear;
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
        if(front!=nullptr){
            front->prev=nullptr;
        }else{
            rear=nullptr; // If the queue becomes empty after dequeue
        }
        delete temp;
    }

    void peek(){
        if(isEmpty()){
            cout<<"Queue is empty, cannot peek any value from the queue";
            return;
        }
        cout<<"\n The front value of the queue is: "<<front->data;
    }


    void display(){
        if(isEmpty()){
            cout<<"Queue is empty, no value to display";
            return;
        }
        Node * temp=front;
        cout<<"\n The values in the queue are: ";
        while(temp!=nullptr){
            cout<<temp->data<<" ";
            temp=temp->next;
        }
    }
};


int main(){
    Queue q;
    int choice;
    while(true){
        cout<<"\n\nQueue Operations Menu:\n";
        cout<<"1. Enqueue\n";
        cout<<"2. Dequeue\n";
        cout<<"3. Peek\n";
        cout<<"4. Display\n";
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
                q.display();
                break;
            case 5:
                cout<<"Exiting...\n";
                return 0;
            default:
                cout<<"Invalid choice, please try again.\n";
        }
    }
}
