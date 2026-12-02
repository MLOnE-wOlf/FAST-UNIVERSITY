#include <iostream>
using namespace std;

// Queue class
class Queue
{
public:
    int arr[100];
    int front, rear;

    Queue()
    {
        front = 0;
        rear = -1;
    }

    bool isEmpty()
    {
        return front > rear;
    }

    void enqueue(int value)
    {
        if (rear == 99)
        {
            cout << "Queue is full\n";
            return;
        }

        arr[++rear] = value;
    }

    int dequeue()
    {
        if (isEmpty())
        {
            cout << "Queue is empty\n";
            return -1;
        }

        return arr[front++];
    }

    int getFront()
    {
        if (isEmpty())
            return -1;

        return arr[front];
    }

    int size()
    {
        return rear - front + 1;
    }
};

// Stack class using two Queue objects
class Stack
{
public:
    Queue q1, q2;

    void push(int value)
    {
        // Put the new value into q2
        q2.enqueue(value);

        // Move all elements from q1 to q2
        while (!q1.isEmpty())
        {
            q2.enqueue(q1.dequeue());
        }

        // Move all elements back from q2 to q1
        while (!q2.isEmpty())
        {
            q1.enqueue(q2.dequeue());
        }
    }

    void pop()
    {
        if (q1.isEmpty())
        {
            cout << "Stack is empty\n";
            return;
        }

        q1.dequeue();
    }

    int top()
    {
        if (q1.isEmpty())
        {
            cout << "Stack is empty\n";
            return -1;
        }

        return q1.getFront();
    }

    bool isEmpty()
    {
        return q1.isEmpty();
    }

    void display()
    {
        for (int i = q1.front; i <= q1.rear; i++)
        {
            cout << q1.arr[i] << " ";
        }

        cout << endl;
    }
};

int main()
{
    Stack s;

    s.push(10);
    s.push(20);
    s.push(30);

    cout << "Stack: ";
    s.display();

    cout << "Top element: " << s.top() << endl;

    s.pop();

    cout << "After pop: ";
    s.display();

    cout << "Top element: " << s.top() << endl;

    return 0;
}