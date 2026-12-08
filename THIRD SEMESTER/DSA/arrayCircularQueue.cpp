#include<iostream>
using namespace std;

const int SIZE=10;
int queue[SIZE];
int front=-1;
int rear=-1;    

class Queue{
    int val;

    public:
    Queue(){
        val=0;      
    }

    bool isEmpty(){
        return front==-1 && rear==-1;
    }

    bool isFull(){
        return front==(rear+1)%SIZE;
    }

    void enqueue(){
        cout<<"\n Enter the value to be inserted into the queue: ";
        cin>>val;
        if(isFull()){
            cout<<"Queue overflow, cannot insert any more values into the queue";
            return;
        }
        if(isEmpty()){
            front=rear=0;
        }else{
            rear=(rear+1)%SIZE;
        }
        queue[rear]=val;
    }

    void dequeue(){
        if(isEmpty()){
            cout<<"Queue underflow, cannot delete any value from the queue";
            return;
        }
        cout<<"\n The deleted value is: "<<queue[front];
        if(front==rear){
            front=rear=-1;
        }else{
            front=(front+1)%SIZE;
        }
    }

    void peek(){
        if(isEmpty()){
            cout<<"Queue is empty, cannot peek any value from the queue";
            return;
        }
        cout<<"\n The front value of the queue is: "<<queue[front];
    }

    void display(){
        if(isEmpty()){
            cout<<"Queue is empty, no value to display";
            return;
        }
        cout<<"\n The values in the queue are: ";
        int i=front;
        while(true){
            cout<<queue[i]<<" ";
            if(i==rear){
                break;
            }
            i=(i+1)%SIZE;
        }
    }

    void reverseQueue(){
        if(isEmpty()){
            cout<<"Queue is empty, cannot reverse the queue";
            return;
        }

        int start=front;
        int end=rear;

        while(start!=end && (start+1)%SIZE!=end){
            swap(queue[start],queue[end]);
            start=(start+1)%SIZE;
            end=(end-1+SIZE)%SIZE; // To handle negative index
        }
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
        cout<<"4. Display Queue\n";
        cout<<"5. Reverse Queue\n";
        cout<<"6. Exit\n";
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
                q.reverseQueue();
                break;
            case 6:
                cout<<"\n Exiting...";
                return 0;
            default:
                cout<<"\n Invalid choice, please try again.";
        }
    }
}