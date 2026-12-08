#include<iostream>
using namespace std;

const int SIZE=5;
int deque[SIZE];
int front=-1;
int rear=-1;

class Deque{
    int val;

    public:
    Deque(){
        val=0;
    }

    bool isEmpty(){
        return front =-1;
    }

    bool isFull(){
        return ((front==0 && rear==SIZE-1) || (front ==rear+1));
    }

    void insertFront(){
        cout<<"Enter the value you want to insert ";
        cin>>val;

        if(isFull()){
            cout<<"Overflow";
            return;
        }

        if(isEmpty()){
            front=rear=0;
        }
        else if(front==0){
            front=SIZE-1;
        }else{
            front=(front-1+SIZE)%SIZE;
        }
        deque[front]=val;
    }

    void insertRear(){
        cout<<"Enter the value ";
        cin>>val;

        if(isFull()){
            cout<<"Overflow";
            return;
        }
        if(isEmpty()){
            front=rear=0;
        }
        else if(rear==SIZE-1){
            rear=0;
        }else{
            rear=(rear+1)%SIZE;
        }
        deque[rear]=val;
    }

    void deleteFront(){
        if(isEmpty()){
            cout<<"Underflow";
            return;
        }
        cout<<"The deleted value is "<<deque[front];
        if(front==rear){
            front=rear=-1;
        }else if(front==SIZE-1){
            front=0;
        }else{
            front=(front+1)%SIZE;
        }
    }

    void deleteRear(){
        if(isEmpty()){
            cout<<"Underflow";
            return;
        }
        cout<<"The deleted value is "<<deque[rear];
        if(front==rear){
            front=rear=-1;
        }else if(rear==0){
            rear=SIZE-1;
        }else{
            rear=(rear-1+SIZE)%SIZE;
        }
    }

    bool search(){
        cout<<"Enter the value you want to search ";
        cin>>val;
        if(isEmpty()){
            cout<<"Deque is empty, cannot search any value";
            return false;
        }

        int i=front;while(true){
            if(deque[i]==val){
                cout<<"Value found at position "<<i;
                return true;
            }
            if(i==rear){
                break;
            }
            i=(i+1)%SIZE;
        }
        cout<<"Value not found";
        return false;
    }
};

int main(){
    Deque d;
    int choice;
    while(true){
        cout<<"\n===== Deque Operations =====\n";
        cout<<"1. Insert at front\n";
        cout<<"2. Insert at rear\n";
        cout<<"3. Delete from front\n";
        cout<<"4. Delete from rear\n";
        cout<<"5. Search for a value\n";
        cout<<"6. Exit\n";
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
                d.search();
                break;
            case 6:
                cout<<"\n Exiting...";
                return 0;
            default:
                cout<<"\n Invalid choice, please try again.";
        }
    }
}