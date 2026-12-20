
#include <iostream>
#include <algorithm>
using namespace std;

class Heap
{
private:
    int heap[100];
    int size;
    int capacity;

public:
    Heap()
    {
        size = 0;
        capacity = 100;
    }

    // 1. Check whether Heap is empty
    bool isEmpty()
    {
        return size == 0;
    }

    // 2. Display Heap
    void display()
    {
        if (isEmpty())
        {
            cout << "Heap is empty." << endl;
            return;
        }

        for (int i = 0; i < size; i++)
        {
            cout << heap[i] << " ";
        }

        cout << endl;
    }

    // 3. Find parent index
    int parent(int i)
    {
        return (i - 1) / 2;
    }

    // 4. Find left child index
    int leftChild(int i)
    {
        return 2 * i + 1;
    }

    // 5. Find right child index
    int rightChild(int i)
    {
        return 2 * i + 2;
    }

    // 6. Insert into Max Heap
    void insert(int value)
    {
        if (size == capacity)
        {
            cout << "Heap is full." << endl;
            return;
        }

        heap[size] = value;

        int i = size;
        size++;

        heapifyUp(i);
    }

    // 7. Heapify Up for Max Heap
    void heapifyUp(int i)
    {
        while (i > 0)
        {
            int p = parent(i);

            if (heap[i] > heap[p])
            {
                swap(heap[i], heap[p]);
                i = p;
            }
            else
            {
                break;
            }
        }
    }

    // 8. Heapify Down for Max Heap
    void heapifyDown(int i)
    {
        while (true)
        {
            int left = leftChild(i);
            int right = rightChild(i);

            int largest = i;

            if (left < size && heap[left] > heap[largest])
                largest = left;

            if (right < size && heap[right] > heap[largest])
                largest = right;

            if (largest == i)
                break;

            swap(heap[i], heap[largest]);

            i = largest;
        }
    }

    // 9. Delete root from Max Heap
    void deleteRoot()
    {
        if (isEmpty())
        {
            cout << "Heap is empty." << endl;
            return;
        }

        heap[0] = heap[size - 1];
        size--;

        if (size > 0)
            heapifyDown(0);
    }

    // 10. Find maximum in Max Heap
    int findMax()
    {
        if (isEmpty())
            return -1;

        return heap[0];
    }

    // 11. Find minimum in Max Heap
    int findMin()
    {
        if (isEmpty())
            return -1;

        int minimum = heap[0];

        for (int i = 1; i < size; i++)
        {
            if (heap[i] < minimum)
                minimum = heap[i];
        }

        return minimum;
    }

    // 12. Build Max Heap from an existing array
    void buildHeap(int arr[], int n)
    {
        if (n > capacity)
        {
            cout << "Array is too large." << endl;
            return;
        }

        size = n;

        for (int i = 0; i < n; i++)
        {
            heap[i] = arr[i];
        }

        for (int i = size / 2 - 1; i >= 0; i--)
        {
            heapifyDown(i);
        }
    }

    // 13. Heap Sort in ascending order
    void heapSort()
    {
        if (isEmpty())
            return;

        int originalSize = size;

        // Build Max Heap
        for (int i = size / 2 - 1; i >= 0; i--)
        {
            heapifyDown(i);
        }

        // Move maximum elements to the end
        for (int i = size - 1; i > 0; i--)
        {
            swap(heap[0], heap[i]);

            size--;

            heapifyDown(0);
        }

        // Restore the array size
        size = originalSize;
    }

    // 14. Insert into Min Heap
    void insertMin(int value)
    {
        if (size == capacity)
        {
            cout << "Heap is full." << endl;
            return;
        }

        heap[size] = value;

        int i = size;
        size++;

        // Min Heapify Up
        while (i > 0)
        {
            int p = parent(i);

            if (heap[i] < heap[p])
            {
                swap(heap[i], heap[p]);
                i = p;
            }
            else
            {
                break;
            }
        }
    }

    // 15. Heapify Down for Min Heap
    void heapifyDownMin(int i)
    {
        while (true)
        {
            int left = leftChild(i);
            int right = rightChild(i);

            int smallest = i;

            if (left < size && heap[left] < heap[smallest])
                smallest = left;

            if (right < size && heap[right] < heap[smallest])
                smallest = right;

            if (smallest == i)
                break;

            swap(heap[i], heap[smallest]);

            i = smallest;
        }
    }

    // 16. Delete root from Min Heap
    void deleteMinRoot()
    {
        if (isEmpty())
        {
            cout << "Heap is empty." << endl;
            return;
        }

        heap[0] = heap[size - 1];
        size--;

        if (size > 0)
            heapifyDownMin(0);
    }

    // 17. Find minimum in Min Heap
    int findMinRoot()
    {
        if (isEmpty())
            return -1;

        return heap[0];
    }

    // 18. Find maximum in Min Heap
    int findMaxMinHeap()
    {
        if (isEmpty())
            return -1;

        int maximum = heap[0];

        for (int i = 1; i < size; i++)
        {
            if (heap[i] > maximum)
                maximum = heap[i];
        }

        return maximum;
    }
};

int main()
{
    Heap h;

    int arr[] = {10, 30, 20, 5, 15, 40, 25};

    // Build Max Heap
    h.buildHeap(arr, 7);

    cout << "Max Heap: ";
    h.display();

    cout << "Maximum: " << h.findMax() << endl;
    cout << "Minimum: " << h.findMin() << endl;

    // Insert
    h.insert(60);

    cout << "After insertion: ";
    h.display();

    // Delete root
    h.deleteRoot();

    cout << "After deleting root: ";
    h.display();

    // Heap Sort
    h.heapSort();

    cout << "After Heap Sort: ";
    h.display();

    return 0;
}
