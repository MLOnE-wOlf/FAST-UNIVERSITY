#include<iostream>
using namespace std;

class Node{
    public:
    int data;
    Node * next;
    Node(int val=0):data(val), next(nullptr){

    }
};

class linkedList{
    Node * head, *tail;
    int val, afterVal;
    public:
    linkedList():head(nullptr), tail(nullptr), val(0), afterVal(0){

    }

    void insertionAtBeginning(){
        cout<<"Enter value for the node";
        cin>>val;
        Node * newNode=new Node(val);
        newNode->next=head;
        head=newNode;
        if(tail==nullptr){
            tail=newNode;
        }
    }

    bool isEmpty(){
        return (head==nullptr);
    }

    void insertionAtEnd(){
        cout<<"Enter value of the node";
        cin>>val;
        Node * newNode=new Node(val);
        if(isEmpty()){
            head=tail=newNode;
            return;
        }

        tail->next=newNode;
        tail=newNode;
    }

    void insertionAfterValue(){
        cout<<"Enter val after which you want to enter the value";
        cin>>afterVal;
        Node * tN=head;
        while(tN!=nullptr && tN->data!=afterVal){
            tN=tN->next;
            if(tN==nullptr){
                cout<<"Value is not present";
                return;
            }

            cout<<"Value found, Enter the value you want to insert";
            cin>>val;

            Node * newNode=new Node(val);
            newNode->next=tN->next;
            tN->next=newNode;
            if(tN==tail){
                tail=newNode;            }
            
        }

    }


    void displayValue(){
        if(isEmpty()){
            cout<<"List empty"<<endl;
            return;
        }

        cout<<"Enter the value to delete";
        cin>>val;
        if(head->data=val){
            Node * temp=head;
            head=head->next;
            if(head==nullptr){
                tail=nullptr;

            }
            delete temp;
            return;
        }

        Node * tN= head;
        Node * previous=nullptr;
        while(tN!=nullptr && tN->data!=val){
            previous=tN;
            tN=tN->next;
        }

        if(tN==nullptr){
            cout<<"Value not found"<<endl;
            return;
        }
        if(tN==tail){
            tail=previous;
            delete tN;
        }
    }



    bool searchBYValue(){
        if(isEmpty()){
            cout<<"List is empty"<<endl;
            return false;
        }

        cout<<"Enter the value you want to find";
        cin>>val;
        Node* tN=head;
        while(tN!=nullptr && tN->data!=val){
            tN=tN->next;
           
        }
         return (tN!=nullptr);
    }

    int countNode(){
        int counter=0;
        if(isEmpty()){
            cout<<"list empty"<<endl;
            return counter;
        }
        for(Node* tN=head; tN!=nullptr; counter++, tN=tN->next){
            return counter;
        }

    }
};

int main(){
    linkedList l1;
    int choice;
    do{
        cout<<"Enter your choice"<<endl;
        cout<<"1. Insertion at beginning"<<endl;
        cout<<"2. Insertion at end"<<endl;
        cout<<"3. Insertion after value"<<endl;
        cout<<"4. Deletion of value"<<endl;
        cout<<"5. Search by value"<<endl;
        cout<<"6. Count number of nodes"<<endl;
        cout<<"7. Exit"<<endl;

        cin>>choice;

        switch(choice){
            case 1:
                l1.insertionAtBeginning();
                break;
            case 2:
                l1.insertionAtEnd();
                break;
            case 3:
                l1.insertionAfterValue();
                break;
            case 4:
                l1.displayValue();
                break;
            case 5:
                if(l1.searchBYValue()){
                    cout<<"Value found"<<endl;
                }else{
                    cout<<"Value not found"<<endl;
                }
                break;
            case 6:
                cout<<"Number of nodes: "<<l1.countNode()<<endl;
                break;
            case 7:
                cout<<"Exiting..."<<endl;
                break;
            default:
                cout<<"Invalid choice, try again."<<endl;
        }
    }while(choice!=7);

    return 0;
}