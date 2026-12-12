#include <iostream>
using namespace std;

class MinHeap {

private:

    int heap[100];
    int size;
    int capacity;

    // Restore Min Heap property by moving upward
    void heapifyUp(int index) {

        while (index > 0) {

            int parent = (index - 1) / 2;

            if (heap[index] < heap[parent]) {

                swap(heap[index], heap[parent]);

                index = parent;
            }
            else {
                break;
            }
        }
    }

    // Restore Min Heap property by moving downward
    void heapifyDown(int index) {

        while (true) {

            int left = 2 * index + 1;
            int right = 2 * index + 2;

            int smallest = index;

            // Check left child
            if (left < size && heap[left] < heap[smallest]) {
                smallest = left;
            }

            // Check right child
            if (right < size && heap[right] < heap[smallest]) {
                smallest = right;
            }

            // Stop if current node is smallest
            if (smallest == index) {
                break;
            }

            // Swap with smaller child
            swap(heap[index], heap[smallest]);

            index = smallest;
        }
    }

    // Display nodes at a particular level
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

public:

    // Constructor
    MinHeap() {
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

    // Insert a new element
    void insert(int value) {

        if (isFull()) {
            cout << "Heap Overflow!\n";
            return;
        }

        heap[size] = value;
        size++;

        heapifyUp(size - 1);

        cout << value << " inserted successfully.\n";
    }

    // Delete the root (minimum value)
    void deleteRoot() {

        if (isEmpty()) {
            cout << "Heap Underflow!\n";
            return;
        }

        cout << "Deleted value: " << heap[0] << endl;

        heap[0] = heap[size - 1];
        size--;

        if (size > 0) {
            heapifyDown(0);
        }
    }

    // Return minimum value without deleting
    int getMin() {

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

    // Build Min Heap from an existing array
    void buildHeap(int arr[], int n) {

        if (n > capacity) {
            cout << "Array is too large!\n";
            return;
        }

        size = n;

        for (int i = 0; i < size; i++) {
            heap[i] = arr[i];
        }

        // Start from the last non-leaf node
        for (int i = size / 2 - 1; i >= 0; i--) {
            heapifyDown(i);
        }

        cout << "Min Heap built successfully.\n";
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

    // Display heap level by level without a queue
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

        cout << "\nMin Heap Tree:\n";

        for (int i = 0; i < levels; i++) {
            printLevel(0, i);
            cout << endl;
        }
    }

    // Return the current number of elements
    int getSize() {
        return size;
    }
};

// Main function
int main() {

    MinHeap h;

    int choice, value;

    do {

        cout << "\n===== MIN HEAP MENU =====\n";
        cout << "1. Insert\n";
        cout << "2. Delete Root\n";
        cout << "3. Get Minimum\n";
        cout << "4. Search\n";
        cout << "5. Display Array\n";
        cout << "6. Display Tree\n";
        cout << "7. Build Heap from Array\n";
        cout << "8. Check Empty\n";
        cout << "9. Check Full\n";
        cout << "10. Get Size\n";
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
                    cout << "Minimum value: " << h.getMin() << endl;
                }
                else {
                    h.getMin();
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

            case 7: {
                int n;

                cout << "Enter number of elements (0-100): ";
                cin >> n;

                if (n < 0 || n > 100) {
                    cout << "Invalid array size!\n";
                    break;
                }

                int arr[100];

                for (int i = 0; i < n; i++) {
                    cout << "Enter element " << i + 1 << ": ";
                    cin >> arr[i];
                }

                h.buildHeap(arr, n);
                break;
            }

            case 8:
                cout << (h.isEmpty() ?
                    "Heap is empty\n" : "Heap is not empty\n");
                break;

            case 9:
                cout << (h.isFull() ?
                    "Heap is full\n" : "Heap is not full\n");
                break;

            case 10:
                cout << "Heap size: " << h.getSize() << endl;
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
