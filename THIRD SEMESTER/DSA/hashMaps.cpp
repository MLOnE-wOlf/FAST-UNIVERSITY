
#include <iostream>
using namespace std;

// ================= NODE CLASS =================

struct Node
{
    int data;
    Node* next;

    Node(int val)
    {
        data = val;
        next = nullptr;
    }
};


// ================= SINGLY LINKED LIST =================

class singlyLL
{
private:

    Node* head;
    Node* tail;

public:

    // Constructor
    singlyLL()
    {
        head = nullptr;
        tail = nullptr;
    }

    // Check whether linked list is empty
    bool isEmpty()
    {
        return head == nullptr;
    }


    // INSERTION
    void insertValue(int val)
    {
        Node* newNode = new Node(val);

        if (isEmpty())
        {
            head = tail = newNode;
            return;
        }

        // Insert at beginning
        newNode->next = head;
        head = newNode;
    }


    // SEARCHING
    bool searchValue(int val)
    {
        Node* temp = head;

        while (temp != nullptr)
        {
            if (temp->data == val)
            {
                return true;
            }

            temp = temp->next;
        }

        return false;
    }


    // DELETION
    bool deleteValue(int val)
    {
        if (isEmpty())
        {
            return false;
        }

        Node* current = head;
        Node* previous = nullptr;

        // Search for value
        while (current != nullptr && current->data != val)
        {
            previous = current;
            current = current->next;
        }

        // Value not found
        if (current == nullptr)
        {
            return false;
        }

        // Delete first node
        if (previous == nullptr)
        {
            head = current->next;

            if (head == nullptr)
            {
                tail = nullptr;
            }
        }
        else
        {
            previous->next = current->next;

            // Delete last node
            if (current == tail)
            {
                tail = previous;
            }
        }

        delete current;
        return true;
    }


    // Destructor
    ~singlyLL()
    {
        Node* current = head;

        while (current != nullptr)
        {
            Node* temp = current;
            current = current->next;
            delete temp;
        }
    }
};


// ================= HASH MAP CLASS =================

class hashMap
{
private:

    int size;
    int index;

    // Array of linked lists
    singlyLL* table;

    // HASH FUNCTION
    int hashFunction(int key)
    {
        return ((key % size) + size) % size;
    }


public:

    // Constructor
    hashMap(int s = 11)
    {
        size = s;
        table = new singlyLL[size];
    }


    // INSERTION
    void insertion(int key)
    {
        index = hashFunction(key);

        // Check duplicate key
        if (table[index].searchValue(key))
        {
            cout << "Key already exists\n";
            return;
        }

        // Insert into calculated index
        table[index].insertValue(key);

        cout << key << " inserted at index "
             << index << endl;
    }


    // SEARCHING
    void searching(int key)
    {
        index = hashFunction(key);

        if (table[index].searchValue(key))
        {
            cout << key << " found at index "
                 << index << endl;
        }
        else
        {
            cout << key << " not found\n";
        }
    }


    // DELETION
    void deletion(int key)
    {
        index = hashFunction(key);

        if (table[index].deleteValue(key))
        {
            cout << key << " deleted successfully\n";
        }
        else
        {
            cout << key << " not found. Cannot delete\n";
        }
    }


    // DISPLAY
    void display()
    {
        for (int i = 0; i < size; i++)
        {
            cout << "Index " << i << " : ";

            // Display each chain
            // Using the searching function is not
            // sufficient for displaying all nodes.
            cout << "(Display function can be added to LL)\n";
        }
    }


    // Destructor
    ~hashMap()
    {
        delete[] table;
    }
};


// ================= MAIN FUNCTION =================

int main()
{
    hashMap h(11);

    // INSERTION
    cout << "\n--- INSERTION ---\n";

    h.insertion(25);
    h.insertion(35);
    h.insertion(45);
    h.insertion(12);
    h.insertion(22);

    // SEARCHING
    cout << "\n--- SEARCHING ---\n";

    h.searching(35);
    h.searching(100);

    // DELETION
    cout << "\n--- DELETION ---\n";

    h.deletion(35);
    h.deletion(100);

    // SEARCH AFTER DELETION
    cout << "\n--- SEARCH AFTER DELETION ---\n";

    h.searching(35);

    return 0;
}
