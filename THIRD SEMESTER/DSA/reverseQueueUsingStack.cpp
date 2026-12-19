#include<iostream>
using namespace std;

struct Node{
    int data;
    Node * next;

    Node(){
        int data=0;
        next=nullptr;
    }
};


class Stack{
    private:
    Node * top;

    public:

    Stack(){
        top=nullptr;
    }

    bool isEmpty(){
        return top=NULL;
    }

    void push(int value){
        Node * newNode=new Node;
        newNode->data=value;
        newNode->next=top;
        newNode=top;
    }

    void pop(){
        if(isEmpty()){
            cout<<"Empty";
            return;
            cout<<"Value poped"<<top->data;
            Node * temp=top;
            top=top->next;
            delete temp;
        }
    }

    int peek(){
        if(top==nullptr){
            cout<<"Empty";
            return;
        }
        return top->data;
    }
};


class Queue{
    private:
    Node * front;
    Node * rear;

    public:

    Queue(){
        front=nullptr;
        rear=nullptr;
    }


    bool isEmpty(){
        return front==nullptr;
    }

    void enqueue(int value){
        Node * newNode= new Node;
        newNode->data=value;
        newNode->next=nullptr;
        if(front==nullptr){
            front=newNode;
            rear=newNode;
        }else{
            rear->next=newNode;
            rear=newNode;
        }
    }


    void deqeue(){
        if(isEmpty()){
            cout<<"Queue is Empty";
            return;
        }

        Node * temp=front;
        front=front->next;
        delete temp;
        if(front=nullptr){
            rear=nullptr;
        }
    }

    int peek(){
        if(isEmpty()){
            cout<<"Empty";
            return -1;
        }
        return front->data;

    }


    void display(){
        if(isEmpty()){
            cout<<"Empty";
            return;

        }

        Node *temp=front;
        while(temp!=nullptr){
            cout<<temp->data<<" ";
            temp=temp->next;
        }
        cout<<endl;
    }
};


void reverseQueue( Queue &q){
    Stack s;

    while(!q.isEmpty()){
        s.push(q.peek());
        q.deqeue();
    }

    while(!s.isEmpty()){
        q.enqueue(s.peek());
        s.pop();
    }

}



int main(){
    Queue q;

    q.enqueue(10);
    q.enqueue(20);
    q.enqueue(30);
    q.enqueue(40);
    q.enqueue(50);

    cout << "Original Queue: ";
    q.display();

    reverseQueue(q);

    cout << "Reversed Queue: ";
    q.display();

    return 0;
}