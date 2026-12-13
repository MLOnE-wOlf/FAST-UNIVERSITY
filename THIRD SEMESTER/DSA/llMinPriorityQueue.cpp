#include<iostream>
using namespace std;

struct Node{
    int value;
    int priority;
    Node * next;

    Node(int val=0, int pri=0){
        value=val;
        priority=pri;
        next=NULL;
    }
};

class PriorityQueue{
    Node * front;
    int val;
    int priority;

    public:
    PriorityQueue():front(NULL), val(0), priority(0){
    }

    bool isEmpty(){
        return front==NULL;
    }

    void enqueue(){
        cout<<"\n Enter the value to be inserted: ";
        cin>>val;
        cout<<" Enter the priority (lower number means higher priority): ";
        cin>>priority;

        Node * newNode=new Node(val, priority);

        // Example: priority 1 is inserted before priority 3.
        // The node with the smallest priority stays at the front.
        if(isEmpty() || priority<front->priority){
            newNode->next=front;
            front=newNode;
            return;
        }

        Node * current=front;
        while(current->next!=NULL && current->next->priority<=priority){
            current=current->next;
        }
        newNode->next=current->next;
        current->next=newNode;
    }

    void dequeue(){
        if(isEmpty()){
            cout<<"\n Queue underflow, cannot delete any value";
            return;
        }

        cout<<"\n The deleted value is: "<<front->value
            <<" (Priority: "<<front->priority<<")";

        Node * temp=front;
        front=front->next;
        delete temp;
    }

    void peek(){
        if(isEmpty()){
            cout<<"\n Queue is empty";
            return;
        }

        cout<<"\n The front value is: "<<front->value;
        cout<<"\n Its priority is: "<<front->priority;
    }

    void display(){
        if(isEmpty()){
            cout<<"\n Queue is empty";
            return;
        }

        cout<<"\n Min priority queue (highest priority first):";
        Node * current=front;
        while(current!=NULL){
            cout<<"\n Value: "<<current->value
                <<", Priority: "<<current->priority;
            current=current->next;
        }
    }
};

int main(){
    PriorityQueue pq;
    int choice;

    while(true){
        cout<<"\n\n===== Linked List Min Priority Queue =====";
        cout<<"\n 1. Enqueue";
        cout<<"\n 2. Dequeue";
        cout<<"\n 3. Peek";
        cout<<"\n 4. Display";
        cout<<"\n 5. Exit";
        cout<<"\n Enter your choice: ";
        cin>>choice;

        switch(choice){
            case 1:
                pq.enqueue();
                break;
            case 2:
                pq.dequeue();
                break;
            case 3:
                pq.peek();
                break;
            case 4:
                pq.display();
                break;
            case 5:
                cout<<"\n Exiting...";
                return 0;
            default:
                cout<<"\n Invalid choice";
        }
    }
}
