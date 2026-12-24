
#include <iostream>
using namespace std;

class Stack {
private:
    int arr[100];
    int top;
    int capacity;

public:
    // Constructor
    Stack(int size) {
        capacity = size;
        top = -1;
    }

    // Check if stack is empty
    bool isEmpty() {
        return top == -1;
    }

    // Check if stack is full
    bool isFull() {
        return top == capacity - 1;
    }

    // Insert element
    void push(int value) {
        if (isFull()) {
            cout << "Stack Overflow!" << endl;
            return;
        }

        top++;
        arr[top] = value;

        cout << value << " pushed into stack." << endl;
    }

    // Remove element
    void pop() {
        if (isEmpty()) {
            cout << "Stack Underflow!" << endl;
            return;
        }

        cout << "Removed element: " << arr[top] << endl;
        top--;
    }

    // Display top element
    void peek() {
        if (isEmpty()) {
            cout << "Stack is empty!" << endl;
            return;
        }

        cout << "Top element: " << arr[top] << endl;
    }

    // Display all elements
    void display() {
        if (isEmpty()) {
            cout << "Stack is empty!" << endl;
            return;
        }

        cout << "Stack elements: ";

        for (int i = top; i >= 0; i--) {
            cout << arr[i] << " ";
        }

        cout << endl;
    }

    // Search an element
    void search(int value) {
        for (int i = top; i >= 0; i--) {
            if (arr[i] == value) {
                cout << value << " found at position "
                     << (top - i + 1) << " from top." << endl;
                return;
            }
        }

        cout << value << " not found!" << endl;
    }

    // Count elements
    int size() {
        return top + 1;
    }
};

int main() {
    int capacity;
    cout << "Enter stack capacity: ";
    cin >> capacity;

    if (capacity <= 0 || capacity > 100) {
        cout << "Invalid capacity!" << endl;
        return 0;
    }

    Stack s(capacity);

    int choice, value;

    do {
        cout << "\n===== STACK MENU =====" << endl;
        cout << "1. Push" << endl;
        cout << "2. Pop" << endl;
        cout << "3. Peek" << endl;
        cout << "4. Display" << endl;
        cout << "5. Search" << endl;
        cout << "6. Size" << endl;
        cout << "7. Check Empty" << endl;
        cout << "8. Check Full" << endl;
        cout << "0. Exit" << endl;

        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                cout << "Enter value: ";
                cin >> value;
                s.push(value);
                break;

            case 2:
                s.pop();
                break;

            case 3:
                s.peek();
                break;

            case 4:
                s.display();
                break;

            case 5:
                cout << "Enter value to search: ";
                cin >> value;
                s.search(value);
                break;

            case 6:
                cout << "Stack size: " << s.size() << endl;
                break;

            case 7:
                cout << (s.isEmpty() ?
                    "Stack is empty." : "Stack is not empty.")
                     << endl;
                break;

            case 8:
                cout << (s.isFull() ?
                    "Stack is full." : "Stack is not full.")
                     << endl;
                break;

            case 0:
                cout << "Program terminated!" << endl;
                break;

            default:
                cout << "Invalid choice!" << endl;
        }

    } while (choice != 0);

    return 0;
}
