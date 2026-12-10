#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* next;

    Node(int value = 0) : data(value), next(nullptr) {}
};

class CircularLinkedList {
    Node* head;
    Node* tail;

public:
    CircularLinkedList() : head(nullptr), tail(nullptr) {}

    ~CircularLinkedList() {
        clear();
    }

    bool isEmpty() const {
        return head == nullptr;
    }

    // Delete all nodes from the circular list.
    void clear() {
        if (isEmpty()) {
            return;
        }

        // Temporarily break the circular link before normal traversal deletion.
        tail->next = nullptr;
        Node* current = head;

        while (true) {
            Node* nextNode = current->next;
            delete current;
            current = nextNode;

            if (current == nullptr) {
                break;
            }
        }

        head = nullptr;
        tail = nullptr;
    }

    void insertionAtBeginning(int value) {
        Node* newNode = new Node(value);

        if (isEmpty()) {
            // The only node points back to itself.
            head = tail = newNode;
            newNode->next = newNode;
            return;
        }

        newNode->next = head;
        head = newNode;
        tail->next = head;
    }

    void insertionAtEnd(int value) {
        Node* newNode = new Node(value);

        if (isEmpty()) {
            // The only node points back to itself.
            head = tail = newNode;
            newNode->next = newNode;
            return;
        }

        tail->next = newNode;
        newNode->next = head;
        tail = newNode;
    }

    void insertionAfterValue(int afterValue, int value) {
        if (isEmpty()) {
            cout << "Linked list is empty.\n";
            return;
        }

        Node* current = head;

        while (true) {
            if (current->data == afterValue) {
                Node* newNode = new Node(value);
                newNode->next = current->next;
                current->next = newNode;

                // Keep tail updated when inserting after the last node.
                if (current == tail) {
                    tail = newNode;
                }
                return;
            }

            current = current->next;
            if (current == head) {
                break;
            }
        }

        cout << "Value " << afterValue << " not found in the linked list.\n";
    }

    void deleteByValue(int value) {
        if (isEmpty()) {
            cout << "Linked list is empty. Cannot delete any node.\n";
            return;
        }

        Node* current = head;
        Node* previous = tail;

        while (true) {
            if (current->data == value) {
                if (head == tail) {
                    delete current;
                    head = nullptr;
                    tail = nullptr;
                    return;
                }

                if (current == head) {
                    head = current->next;
                    tail->next = head;
                } else if (current == tail) {
                    tail = previous;
                    tail->next = head;
                } else {
                    previous->next = current->next;
                }

                delete current;
                cout << "Node with value " << value << " deleted.\n";
                return;
            }

            previous = current;
            current = current->next;
            if (current == head) {
                break;
            }
        }

        cout << "Value " << value << " not found in the linked list.\n";
    }

    int searchByValue(int value) const {
        if (isEmpty()) {
            return -1;
        }

        int position = 0;
        Node* current = head;

        while (true) {
            if (current->data == value) {
                return position;
            }

            position++;
            current = current->next;
            if (current == head) {
                break;
            }
        }

        return -1;
    }

    int countNodes() const {
        if (isEmpty()) {
            return 0;
        }

        int count = 0;
        Node* current = head;

        while (true) {
            count++;
            current = current->next;
            if (current == head) {
                break;
            }
        }

        return count;
    }

    int maxValue() const {
        if (isEmpty()) {
            return -1;
        }

        int maximum = head->data;
        Node* current = head->next;

        while (current != head) {
            if (current->data > maximum) {
                maximum = current->data;
            }
            current = current->next;
        }

        return maximum;
    }

    // Reversing reconnects every node and makes the old head the new tail.
    void reverse() {
        if (isEmpty() || head == tail) {
            return;
        }

        Node* previous = tail;
        Node* current = head;
        Node* nextNode = nullptr;

        while (true) {
            nextNode = current->next;
            current->next = previous;
            previous = current;
            current = nextNode;

            if (current == head) {
                break;
            }
        }

        tail = head;
        head = previous;
    }

    void display() const {
        if (isEmpty()) {
            cout << "Linked list is empty.\n";
            return;
        }

        Node* current = head;

        while (true) {
            cout << current->data << " ";
            current = current->next;
            if (current == head) {
                break;
            }
        }
        cout << "(back to head)\n";
    }
};

int main() {
    CircularLinkedList list;
    int choice, value, afterValue;

    while (true) {
        cout << "\n===== Circular Linked List =====\n";
        cout << "1. Insert at beginning\n";
        cout << "2. Insert at end\n";
        cout << "3. Insert after a value\n";
        cout << "4. Delete by value\n";
        cout << "5. Search by value\n";
        cout << "6. Count nodes\n";
        cout << "7. Find maximum value\n";
        cout << "8. Reverse list\n";
        cout << "9. Display list\n";
        cout << "10. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            cout << "Enter value: ";
            cin >> value;
            list.insertionAtBeginning(value);
            break;
        case 2:
            cout << "Enter value: ";
            cin >> value;
            list.insertionAtEnd(value);
            break;
        case 3:
            cout << "Enter value after which to insert: ";
            cin >> afterValue;
            cout << "Enter new value: ";
            cin >> value;
            list.insertionAfterValue(afterValue, value);
            break;
        case 4:
            cout << "Enter value to delete: ";
            cin >> value;
            list.deleteByValue(value);
            break;
        case 5:
            cout << "Enter value to search: ";
            cin >> value;
            if (list.searchByValue(value) == -1) {
                cout << "Value not found in the linked list.\n";
            } else {
                cout << "Value found at position " << list.searchByValue(value) << ".\n";
            }
            break;
        case 6:
            cout << "Number of nodes: " << list.countNodes() << "\n";
            break;
        case 7:
            if (list.isEmpty()) {
                cout << "Linked list is empty.\n";
            } else {
                cout << "Maximum value: " << list.maxValue() << "\n";
            }
            break;
        case 8:
            list.reverse();
            cout << "Linked list reversed.\n";
            break;
        case 9:
            list.display();
            break;
        case 10:
            cout << "Exiting...\n";
            return 0;
        default:
            cout << "Invalid choice.\n";
        }
    }
}