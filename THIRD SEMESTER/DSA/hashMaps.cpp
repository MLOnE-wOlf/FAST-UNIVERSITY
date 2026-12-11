
#include <iostream>
#include <vector>
#include <list>
#include <string>
using namespace std;

class HashMap {

private:

    // Each bucket contains a linked list
    vector<list<pair<string, int>>> table;

    int capacity;
    int currentSize;

    // Hash Function
    int hashFunction(string key) {

        int hash = 0;

        for (char ch : key) {
            hash = (hash * 31 + ch) % capacity;
        }

        return hash;
    }

    // Rehashing when load factor becomes high
    void rehash() {

        vector<list<pair<string, int>>> oldTable = table;

        capacity = capacity * 2;

        table.clear();
        table.resize(capacity);

        currentSize = 0;

        for (auto bucket : oldTable) {

            for (auto element : bucket) {

                insert(element.first, element.second);

            }
        }

        cout << "Hash table resized successfully!\n";
    }

public:

    // Constructor
    HashMap(int size = 10) {

        capacity = size;
        currentSize = 0;

        table.resize(capacity);
    }

    // INSERT
    void insert(string key, int value) {

        int index = hashFunction(key);

        // Check if key already exists
        for (auto &element : table[index]) {

            if (element.first == key) {

                element.second = value;

                cout << "Key updated successfully!\n";
                return;
            }
        }

        // Insert new key-value pair
        table[index].push_back({key, value});

        currentSize++;

        cout << "Inserted successfully!\n";

        // Check load factor
        if (loadFactor() > 0.75) {

            rehash();
        }
    }

    // SEARCH
    void search(string key) {

        int index = hashFunction(key);

        for (auto element : table[index]) {

            if (element.first == key) {

                cout << "Key Found!\n";
                cout << "Key: " << element.first << endl;
                cout << "Value: " << element.second << endl;

                return;
            }
        }

        cout << "Key not found!\n";
    }

    // DELETE
    void remove(string key) {

        int index = hashFunction(key);

        for (auto it = table[index].begin();
             it != table[index].end(); it++) {

            if (it->first == key) {

                table[index].erase(it);

                currentSize--;

                cout << "Deleted successfully!\n";

                return;
            }
        }

        cout << "Key not found!\n";
    }

    // UPDATE
    void update(string key, int newValue) {

        int index = hashFunction(key);

        for (auto &element : table[index]) {

            if (element.first == key) {

                element.second = newValue;

                cout << "Updated successfully!\n";

                return;
            }
        }

        cout << "Key not found!\n";
    }

    // DISPLAY
    void display() {

        cout << "\n----- HASH MAP -----\n";

        for (int i = 0; i < capacity; i++) {

            cout << "Bucket " << i << ": ";

            for (auto element : table[i]) {

                cout << "[" << element.first
                     << " : " << element.second << "] -> ";
            }

            cout << "NULL\n";
        }

        cout << "--------------------\n";
    }

    // GET SIZE
    int size() {

        return currentSize;
    }

    // CHECK EMPTY
    bool empty() {

        return currentSize == 0;
    }

    // LOAD FACTOR
    double loadFactor() {

        return (double)currentSize / capacity;
    }

    // GET VALUE
    bool get(string key, int &value) {

        int index = hashFunction(key);

        for (auto element : table[index]) {

            if (element.first == key) {

                value = element.second;

                return true;
            }
        }

        return false;
    }

};


// MAIN FUNCTION
int main() {

    HashMap map(5);

    int choice;
    string key;
    int value;

    do {

        cout << "\n========== HASH MAP MENU ==========\n";

        cout << "1. Insert\n";
        cout << "2. Search\n";
        cout << "3. Delete\n";
        cout << "4. Update\n";
        cout << "5. Display\n";
        cout << "6. Get Value\n";
        cout << "7. Size\n";
        cout << "8. Check Empty\n";
        cout << "9. Load Factor\n";
        cout << "0. Exit\n";

        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {

            case 1:

                cout << "Enter key: ";
                cin >> key;

                cout << "Enter value: ";
                cin >> value;

                map.insert(key, value);

                break;

            case 2:

                cout << "Enter key to search: ";
                cin >> key;

                map.search(key);

                break;

            case 3:

                cout << "Enter key to delete: ";
                cin >> key;

                map.remove(key);

                break;

            case 4:

                cout << "Enter key: ";
                cin >> key;

                cout << "Enter new value: ";
                cin >> value;

                map.update(key, value);

                break;

            case 5:

                map.display();

                break;

            case 6: {

                cout << "Enter key: ";
                cin >> key;

                if (map.get(key, value)) {

                    cout << "Value = " << value << endl;

                } else {

                    cout << "Key not found!\n";
                }

                break;
            }

            case 7:

                cout << "Total elements: " << map.size() << endl;

                break;

            case 8:

                if (map.empty()) {

                    cout << "Hash Map is empty!\n";

                } else {

                    cout << "Hash Map is not empty!\n";
                }

                break;

            case 9:

                cout << "Load Factor: " << map.loadFactor() << endl;

                break;

            case 0:

                cout << "Exiting program...\n";

                break;

            default:

                cout << "Invalid choice!\n";
        }

    } while (choice != 0);

    return 0;
}
