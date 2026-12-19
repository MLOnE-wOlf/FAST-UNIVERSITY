#include<iostream>
using namespace std;
const int SIZE=20;

class Stack{
    int arr[SIZE];
    int top;

    public:
    Stack(){
        top=-1;
    }


    bool isEmpty(){
        return top=-1;
    }

    bool isFull(){
        return top=SIZE-1;
    }

    void push(int value){
        if(isFull()){
            cout<<"Overflow";
            return ;
        }

        top++;
        arr[top]=value;
    }


    void pop(){
        if(isEmpty()){
            cout<<"Underflow";
            return;
        }

        top--;
    }

    int peek(){
        if(isEmpty()){
            cout<<"Underflow";
            return -1;
        }

        return arr[top];
    }
};


class Queue
{
private:
    int arr[SIZE];
    int front;
    int rear;
    int count;

public:
    Queue()
    {
        front = -1;
        rear = -1;
        count = 0;
    }

    bool isEmpty()
    {
        return count == 0;
    }

    bool isFull()
    {
        return count == SIZE;
    }

    int size()
    {
        return count;
    }

    void enqueue(int value)
    {
        if (isFull())
        {
            cout << "Queue is full\n";
            return;
        }

        if (isEmpty())
            front = 0;

        rear = (rear + 1) % SIZE;
        arr[rear] = value;
        count++;
    }

    void dequeue()
    {
        if (isEmpty())
        {
            cout << "Queue is empty\n";
            return;
        }

        if (front == rear)
        {
            front = rear = -1;
        }
        else
        {
            front = (front + 1) % SIZE;
        }

        count--;
    }

    int size(){
        return count;
    }

    int peek()
    {
        if (isEmpty())
            return -1;

        return arr[front];
    }

    void display()
    {
        if (isEmpty())
        {
            cout << "Queue is empty\n";
            return;
        }

        int i = front;

        for (int j = 0; j < count; j++)
        {
            cout << arr[i] << " ";
            i = (i + 1) % SIZE;
        }

        cout << endl;
    }


    bool search(int value){
        if(isEmpty()){
            cout<<"Underflow";
            return false;
        }

        int i = front;

    for (int j = 0; j < count; j++)
    {
        if (arr[i] == value)
            return true;

        i = (i + 1) % SIZE;
    }

    return false;
    }

};

void reverseKth(Queue &q, int k){
    
    if(k<=0 || k>q.size()){
        cout<<"Invalid";
        return;
    }

    Stack s;
    int n=q.size();

    for(int i=0; i<k; i++){
        s.push(q.peek());
        q.dequeue();
    }


    while(!s.isEmpty()){
        q.enqueue(s.peek());
        s.pop();
    }

    for(int i=0; i<n-k; i++){
        q.enqueue(q.peek());
        q.dequeue();
    }
}



int main()
{
    Queue q;

    q.enqueue(10);
    q.enqueue(20);
    q.enqueue(30);
    q.enqueue(40);
    q.enqueue(50);

    cout << "Original Queue: ";
    q.display();

    int k = 3;

    reverseKth(q, k);

    cout << "After reversing first "
         << k << " elements: ";

    q.display();

    return 0;
}