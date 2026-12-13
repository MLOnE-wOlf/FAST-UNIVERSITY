#include<iostream>
using namespace std;

const int SIZE=10;

struct Item{
    int value;
    int priority;
};

Item priorityQueue[SIZE];
int rear=-1;

class PriorityQueue{
    int val;
    int priority;

    public:
    PriorityQueue():val(0),priority(0){
    }

    bool isEmpty(){
        return rear==-1;
    }

    bool isFull(){
        return rear==SIZE-1;
    }

    void enqueue(){
        cout<<"\n Enter the value to be inserted into the priority queue: ";
        cin>>val;
        cout<<"\n Enter the priority of the value (lower number means higher priority): ";
        cin>>priority;

        if(isFull()){
            cout<<"Queue overflow, cannot insert any more values";
            return;
        }

        Item newItem;
        newItem.value=val;
        newItem.priority=priority;

        // Example: priority 1 is before priority 3.
        // In a min priority queue, smaller priority number is removed first.
        int i;
        for(i=rear; i>=0; i--){
            if(priorityQueue[i].priority > priority){
                priorityQueue[i+1]=priorityQueue[i];
            }else{
                break;
            }
        }
        priorityQueue[i+1]=newItem;
        rear++;
    }

    void dequeue(){
        if(isEmpty()){
            cout<<"Queue underflow, cannot delete any value";
            return;
        }

        cout<<"\n The deleted value is: "<<priorityQueue[0].value;

        // The first element has the minimum priority.
        for(int i=0; i<rear; i++){
            priorityQueue[i]=priorityQueue[i+1];
        }
        rear--;
    }

    void peek(){
        if(isEmpty()){
            cout<<"Queue is empty";
            return;
        }

        // Example: value 20 with priority 1 will be at the front.
        cout<<"\n The value at the front is: "<<priorityQueue[0].value;
        cout<<"\n Its priority is: "<<priorityQueue[0].priority;
    }

    void display(){
        if(isEmpty()){
            cout<<"Queue is empty, no value to display";
            return;
        }

        cout<<"\n The min priority queue (highest priority first) is:";
        for(int i=0; i<=rear; i++){
            cout<<"\n Value: "<<priorityQueue[i].value
                <<", Priority: "<<priorityQueue[i].priority;
        }
    }
};

int main(){
    PriorityQueue pq;
    int choice;

    while(true){
        cout<<"\n\n===== Min Priority Queue =====";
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
