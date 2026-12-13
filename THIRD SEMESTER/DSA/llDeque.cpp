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

class Dequeu{
    Node * front, * rear;
    int val;

    public:
    Dequeu():val(0), front(nullptr), rear(nullptr){

    }

    bool isEmpty(){
        return front==nullptr;
    }

    void insertFront(){
        cout<<"\n Enter the value to be inserted at the front of the deque: ";
        cin>>val;
        Node * newNode=new Node(val);
        if(isEmpty()){
            front=rear=newNode;
            return;
        }
        newNode->next=front;
        front->prev=newNode;
        front=newNode;
    }

    void insertRear(){
        cout<<"\n Enter the value to be inserted at the rear of the deque: ";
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

    void deleteFront(){
        if(isEmpty()){
            cout<<"Deque underflow, cannot delete any value from the front of the deque";
            return;
        }
        cout<<"\n The deleted value from the front is: "<<front->data;
        Node * temp=front;
        front=front->next;
        if(front!=nullptr){
            front->prev=nullptr;
        }else{
            rear=nullptr; // If the deque becomes empty after deletion
        }
        delete temp;
    }

    void deleteRear(){
        if(isEmpty()){
            cout<<"Deque underflow, cannot delete any value from the rear of the deque";
            return;
        }
        cout<<"\n The deleted value from the rear is: "<<rear->data;
        Node * temp=rear;
        rear=rear->prev;
        if(rear!=nullptr){
            rear->next=nullptr;
        }else{
            front=nullptr; // If the deque becomes empty after deletion
        }
        delete temp;
    }

    void peekFront(){
        if(isEmpty()){
            cout<<"Deque is empty, cannot peek any value from the front of the deque";
            return;
        }
        cout<<"\n The front value of the deque is: "<<front->data;
    }

    void search(){
        if(isEmpty()){
            cout<<"Deque is empty, cannot search any value in the deque";
            return;
        }
        cout<<"\n Enter the value to be searched in the deque: ";
        cin>>val;
        Node * temp=front;
        while(temp!=nullptr && temp->data!=val){
            temp=temp->next;
        }
        if(temp==nullptr){
            cout<<"\n The value is not found in the deque";
            return;
        }else{
            cout<<"\n The value is found in the deque";
        }
    }
};

int main(){
    Dequeu d;
    int choice;
    while(true){
        cout<<"\n===== Deque Operations =====\n";
        cout<<"1. Insert at front\n";
        cout<<"2. Insert at rear\n";
        cout<<"3. Delete from front\n";
        cout<<"4. Delete from rear\n";
        cout<<"5. Peek at front\n";
        cout<<"6. Search for a value\n";
        cout<<"7. Exit\n";
        cout<<"Enter your choice: ";
        cin>>choice;

        switch(choice){
            case 1:
                d.insertFront();
                break;
            case 2:
                d.insertRear();
                break;
            case 3:
                d.deleteFront();
                break;
            case 4:
                d.deleteRear();
                break;
            case 5:
                d.peekFront();
                break;
            case 6:
                d.search();
                break;
            case 7:
                cout<<"\n Exiting...";
                return 0;
            default:
                cout<<"\n Invalid choice, please try again.";
        }
    }
}