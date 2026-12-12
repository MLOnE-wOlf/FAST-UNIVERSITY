
#include <iostream>
using namespace std;

class MaxHeap {
private:
    int heap[100];
    int size;
    int capacity;

    // Move an element upward to restore Max Heap property
    void heapifyUp(int index) {

        while (index > 0) {

            int parent = (index - 1) / 2;   //parent index=(index-1)/2

            if (heap[index] > heap[parent]) {

                swap(heap[index], heap[parent]);

                index = parent;
            }
            else {
                break;
            }
        }
    }

    // Move an element downward to restore Max Heap property
    void heapifyDown(int index) {

        while (true) {

            int left = 2 * index + 1;
            int right = 2 * index + 2;

            int largest = index;

            // Check left child
            if (left < size && heap[left] > heap[largest]) {
                largest = left;
            }

            // Check right child
            if (right < size && heap[right] > heap[largest]) {
                largest = right;
            }

            // Stop if current node is largest
            if (largest == index) {
                break;
            }

            // Swap with larger child
            swap(heap[index], heap[largest]);

            // Continue from child's position
            index = largest;
        }
    }

public:

    // Constructor
    MaxHeap() {
        size = 0;
        capacity = 100;
    }

    // Check whether heap is empty
    bool isEmpty() {
        return size == 0;
    }

    // Check whether heap is full
    bool isFull() {
        return size == capacity;
    }

    // Insert a new value
    void insert(int value) {

        if (isFull()) {
            cout << "Heap Overflow!\n";
            return;
        }

        // Insert at the next available position
        heap[size] = value;
        size++;

        // Restore Max Heap property
        heapifyUp(size - 1);

        cout << value << " inserted successfully.\n";
    }

    // Delete the root (maximum value)
    void deleteRoot() {

        if (isEmpty()) {
            cout << "Heap Underflow!\n";
            return;
        }

        cout << "Deleted value: " << heap[0] << endl;

        // Replace root with last element
        heap[0] = heap[size - 1];

        // Reduce heap size
        size--;

        // Restore Max Heap property
        if (size > 0) {
            heapifyDown(0);
        }
    }

    // Get maximum value without deleting it
    int getMax() {

        if (isEmpty()) {
            cout << "Heap is empty!\n";
            return -1;
        }

        return heap[0];
    }

    // Search for a value
    bool search(int value) {

        for (int i = 0; i < size; i++) {

            if (heap[i] == value) {
                return true;
            }
        }

        return false;
    }

    // Display heap as an array
    void display() {

        if (isEmpty()) {
            cout << "Heap is empty!\n";
            return;
        }

        cout << "Heap elements: ";

        for (int i = 0; i < size; i++) {
            cout << heap[i] << " ";
        }

        cout << endl;
    }

    // Display heap as a tree, without using a queue
    void printLevel(int index, int level) {

        if (index >= size) {
            return;
        }

        if (level == 0) {
            cout << heap[index] << " ";
        }
        else {
            printLevel(2 * index + 1, level - 1);
            printLevel(2 * index + 2, level - 1);
        }
    }

    void buildHeap() {

    // Start from the last non-leaf node
    for (int i = size / 2 - 1; i >= 0; i--) {

        heapifyDown(i);
    }
}

    void displayTree() {

        if (isEmpty()) {
            cout << "Heap is empty!\n";
            return;
        }

        int levels = 0;
        int nodes = size;

        while (nodes > 0) {
            levels++;
            nodes /= 2;
        }

        cout << "\nHeap Tree:\n";

        for (int i = 0; i < levels; i++) {
            printLevel(0, i);
            cout << endl;
        }
    }
};

// Main function
int main() {

    MaxHeap h;
    int choice, value;

    do {

        cout << "\n===== MAX HEAP MENU =====\n";
        cout << "1. Insert\n";
        cout << "2. Delete Root\n";
        cout << "3. Get Maximum\n";
        cout << "4. Search\n";
        cout << "5. Display Array\n";
        cout << "6. Display Tree\n";
        cout << "7. Check Empty\n";
        cout << "8. Check Full\n";
        cout << "0. Exit\n";

        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {

            case 1:
                cout << "Enter value: ";
                cin >> value;
                h.insert(value);
                break;

            case 2:
                h.deleteRoot();
                break;

            case 3:
                if (!h.isEmpty()) {
                    cout << "Maximum value: " << h.getMax() << endl;
                }
                else {
                    h.getMax();
                }
                break;

            case 4:
                cout << "Enter value to search: ";
                cin >> value;

                if (h.search(value)) {
                    cout << "Value found!\n";
                }
                else {
                    cout << "Value not found!\n";
                }
                break;

            case 5:
                h.display();
                break;

            case 6:
                h.displayTree();
                break;

            case 7:
                cout << (h.isEmpty() ? "Heap is empty\n" : "Heap is not empty\n");
                break;

            case 8:
                cout << (h.isFull() ? "Heap is full\n" : "Heap is not full\n");
                break;

            case 0:
                cout << "Program terminated.\n";
                break;

            default:
                cout << "Invalid choice!\n";
        }

    } while (choice != 0);

    return 0;
}
