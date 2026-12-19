
#include <iostream>
#include <string>
using namespace std;

class Stack
{
private:
    struct Node
    {
        char data;
        Node* next;
    };

    Node* top;

public:
    Stack()
    {
        top = nullptr;
    }

    bool isEmpty()
    {
        return top == nullptr;
    }

    void push(char value)
    {
        Node* newNode = new Node;
        newNode->data = value;
        newNode->next = top;
        top = newNode;
    }

    void pop()
    {
        if (isEmpty())
        {
            cout << "Underflow\n";
            return;
        }

        Node* temp = top;
        top = top->next;
        delete temp;
    }

    char peek()
    {
        if (isEmpty())
        {
            cout << "Stack is Empty\n";
            return '\0';
        }

        return top->data;
    }

    void reverseString(string str)
    {
        // Push every character into stack
        for (int i = 0; i < str.length(); i++)
        {
            push(str[i]);
        }

        // Pop characters to reverse the string
        string reversed = "";

        while (!isEmpty())
        {
            reversed += peek();
            pop();
        }

        cout << "Reversed String: " << reversed << endl;
    }

    ~Stack()
    {
        while (!isEmpty())
        {
            pop();
        }
    }
};

int main()
{
    Stack s1;

    string str;

    cout << "Enter a string: ";
    cin >> str;

    s1.reverseString(str);

    return 0;
}
