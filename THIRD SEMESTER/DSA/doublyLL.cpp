#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* previous;
    Node* next;

    Node(int value = 0) : data(value), previous(nullptr), next(nullptr) {}
};

class DoublyLinkedList {
    Node* head;
    Node* tail;

public:
    DoublyLinkedList() : head(nullptr), tail(nullptr) {}

    ~DoublyLinkedList() {
        clear();
    }

    bool isEmpty() const {
        return head == nullptr;
    }

    // Delete all nodes and reset the list to empty.
    void clear() {
        Node* current = head;

        while (current != nullptr) {
            Node* nextNode = current->next;
            delete current;
            current = nextNode;
        }

        head = nullptr;
        tail = nullptr;
    }

    void insertionAtBeginning(int value) {
        Node* newNode = new Node(value);
        newNode->next = head;

        if (head == nullptr) {
            tail = newNode;
        } else {
            head->previous = newNode;
        }

        head = newNode;
    }

    void insertionAtEnd(int value) {
        Node* newNode = new Node(value);

        if (tail == nullptr) {
            head = newNode;
            tail = newNode;
            return;
        }

        tail->next = newNode;
        newNode->previous = tail;
        tail = newNode;
    }

    void insertionAfterValue(int afterValue, int value) {
        if (isEmpty()) {
            cout << "Linked list is empty.\n";
            return;
        }

        Node* current = head;

        while (current != nullptr && current->data != afterValue) {
            current = current->next;
        }

        if (current == nullptr) {
            cout << "Value " << afterValue << " not found in the linked list.\n";
            return;
        }

        Node* newNode = new Node(value);
        newNode->next = current->next;
        newNode->previous = current;

        if (current->next != nullptr) {
            current->next->previous = newNode;
        } else {
            tail = newNode;
        }

        current->next = newNode;
    }

    void deleteByValue(int value) {
        if (isEmpty()) {
            cout << "Linked list is empty. Cannot delete any node.\n";
            return;
        }

        Node* current = head;

        while (current != nullptr && current->data != value) {
            current = current->next;
        }

        if (current == nullptr) {
            cout << "Value " << value << " not found in the linked list.\n";
            return;
        }

        if (current == head) {
            head = current->next;
        }

        if (current == tail) {
            tail = current->previous;
        }

        if (current->previous != nullptr) {
            current->previous->next = current->next;
        }

        if (current->next != nullptr) {
            current->next->previous = current->previous;
        }

        delete current;
        cout << "Node with value " << value << " deleted.\n";
    }

    int searchByValue(int value) const {
        int position = 0;
        Node* current = head;

        while (current != nullptr) {
            if (current->data == value) {
                return position;
            }
            position++;
            current = current->next;
        }

        return -1;
    }

    int countNodes() const {
        int count = 0;
        Node* current = head;

        while (current != nullptr) {
            count++;
            current = current->next;
        }

        return count;
    }

    int maxValue() const {
        if (isEmpty()) {
            return -1;
        }

        int maximum = head->data;
        Node* current = head->next;

        while (current != nullptr) {
            if (current->data > maximum) {
                maximum = current->data;
            }
            current = current->next;
        }

        return maximum;
    }

    // Swap previous and next pointers as the list is traversed forward.
    void reverse() {
        Node* current = head;
        Node* newTail = head;

        while (current != nullptr) {
            Node* nextNode = current->next;
            current->next = current->previous;
            current->previous = nextNode;
            newTail = current;
            current = nextNode;
        }

        tail = head;
        head = newTail;

        if (head != nullptr) {
            head->previous = nullptr;
        }
        if (tail != nullptr) {
            tail->next = nullptr;
        }
    }

    void displayForward() const {
        if (isEmpty()) {
            cout << "Linked list is empty.\n";
            return;
        }

        Node* current = head;

        while (current != nullptr) {
            cout << current->data;
            if (current->next != nullptr) {
                cout << " <-> ";
            }
            current = current->next;
        }
        cout << "\n";
    }

    void displayBackward() const {
        if (isEmpty()) {
            cout << "Linked list is empty.\n";
            return;
        }

        Node* current = tail;

        while (current != nullptr) {
            cout << current->data;
            if (current->previous != nullptr) {
                cout << " <-> ";
            }
            current = current->previous;
        }
        cout << "\n";
    }
};

int main() {
    DoublyLinkedList list;
    int choice, value, afterValue;

    while (true) {
        cout << "\n===== Doubly Linked List =====\n";
        cout << "1. Insert at beginning\n";
        cout << "2. Insert at end\n";
        cout << "3. Insert after a value\n";
        cout << "4. Delete by value\n";
        cout << "5. Search by value\n";
        cout << "6. Count nodes\n";
        cout << "7. Find maximum value\n";
        cout << "8. Reverse list\n";
        cout << "9. Display forward\n";
        cout << "10. Display backward\n";
        cout << "11. Exit\n";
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
            list.displayForward();
            break;
        case 10:
            list.displayBackward();
            break;
        case 11:
            cout << "Exiting...\n";
            return 0;
        default:
            cout << "Invalid choice.\n";
        }
    }
}
