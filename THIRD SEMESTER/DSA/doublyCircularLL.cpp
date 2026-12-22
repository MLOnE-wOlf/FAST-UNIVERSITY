#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* previous;
    Node* next;

    Node(int value = 0) : data(value), previous(nullptr), next(nullptr) {}
};

class DoublyCircularLinkedList {
    Node* head;
    Node* tail;

public:
    DoublyCircularLinkedList() : head(nullptr), tail(nullptr) {}

    ~DoublyCircularLinkedList() {
        clear();
    }

    bool isEmpty() const {
        return head == nullptr;
    }

    // Delete all nodes safely.
    void clear() {
        if (isEmpty()) {
            return;
        }

        // Break the circular links before linear traversal.
        tail->next = nullptr;
        head->previous = nullptr;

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

        if (isEmpty()) {
            // A single node links to itself in both directions.
            head = tail = newNode;
            newNode->previous = newNode;
            newNode->next = newNode;
            return;
        }

        newNode->next = head;
        newNode->previous = tail;
        head->previous = newNode;
        tail->next = newNode;
        head = newNode;
    }

    void insertionAtEnd(int value) {
        Node* newNode = new Node(value);

        if (isEmpty()) {
            // A single node links to itself in both directions.
            head = tail = newNode;
            newNode->previous = newNode;
            newNode->next = newNode;
            return;
        }

        newNode->previous = tail;
        newNode->next = head;
        tail->next = newNode;
        head->previous = newNode;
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
                newNode->previous = current;
                current->next->previous = newNode;
                current->next = newNode;

                // Inserting after tail creates a new tail.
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
        while (true) {
            if (current->data == value) {
                if (head == tail) {
                    delete current;
                    head = nullptr;
                    tail = nullptr;
                    return;
                }

                // Reconnect both neighbors before deleting.
                current->previous->next = current->next;
                current->next->previous = current->previous;

                if (current == head) {
                    head = current->next;
                }
                if (current == tail) {
                    tail = current->previous;
                }

                delete current;
                cout << "Node with value " << value << " deleted.\n";
                return;
            }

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

    // Swap previous and next pointers for every node.
    void reverse() {
        if (isEmpty() || head == tail) {
            return;
        }

        Node* current = head;
        while (true) {
            Node* nextNode = current->next;
            Node* previousNode = current->previous;
            current->next = previousNode;
            current->previous = nextNode;
            current = nextNode;

            if (current == head) {
                break;
            }
        }

        Node* oldHead = head;
        head = tail;
        tail = oldHead;
    }

    void displayForward() const {
        if (isEmpty()) {
            cout << "Linked list is empty.\n";
            return;
        }

        Node* current = head;
        while (true) {
            cout << current->data;
            current = current->next;

            if (current == head) {
                break;
            }
            cout << " <-> ";
        }
        cout << " <-> (head)\n";
    }

    void displayBackward() const {
        if (isEmpty()) {
            cout << "Linked list is empty.\n";
            return;
        }

        Node* current = tail;
        while (true) {
            cout << current->data;
            current = current->previous;

            if (current == tail) {
                break;
            }
            cout << " <-> ";
        }
        cout << " <-> (tail)\n";
    }
};

int main() {
    DoublyCircularLinkedList list;
    int choice, value, afterValue;

    while (true) {
        cout << "\n===== Doubly Circular Linked List =====\n";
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