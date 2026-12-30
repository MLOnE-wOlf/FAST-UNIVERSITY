
#include <iostream>
#include <map>
#include <vector>
#include <queue>
#include <string>
#include <algorithm>
#include <limits>

using namespace std;

class NetworkSimulator {

private:
    // Adjacency List representation of Graph
    map<string, vector<string>> network;

public:

    // 1. Add a computer
    void addComputer(string name) {

        if (network.find(name) != network.end()) {
            cout << "Computer already exists!\n";
            return;
        }

        network[name] = vector<string>();

        cout << name << " added successfully!\n";
    }

    // 2. Connect two computers
    void connectComputers(string a, string b) {

        if (network.find(a) == network.end() ||
            network.find(b) == network.end()) {

            cout << "One or both computers do not exist!\n";
            return;
        }

        if (a == b) {
            cout << "A computer cannot connect to itself!\n";
            return;
        }

        if (find(network[a].begin(),
                 network[a].end(), b) != network[a].end()) {

            cout << "Computers are already connected!\n";
            return;
        }

        network[a].push_back(b);
        network[b].push_back(a);

        cout << a << " connected to " << b << " successfully!\n";
    }

    // 3. Display network topology
    void displayNetwork() {

        if (network.empty()) {
            cout << "Network is empty!\n";
            return;
        }

        cout << "\n===== NETWORK TOPOLOGY =====\n";

        for (auto computer : network) {

            cout << computer.first << " --> ";

            if (computer.second.empty()) {
                cout << "No connections";
            }

            for (string connected : computer.second) {
                cout << connected << " ";
            }

            cout << endl;
        }
    }

    // 4. Search computer
    void searchComputer(string name) {

        if (network.find(name) != network.end()) {
            cout << name << " exists in the network.\n";
        }
        else {
            cout << name << " not found!\n";
        }
    }

    // 5. Check direct connection
    void checkConnection(string a, string b) {

        if (network.find(a) == network.end() ||
            network.find(b) == network.end()) {

            cout << "Computer not found!\n";
            return;
        }

        if (find(network[a].begin(),
                 network[a].end(), b) != network[a].end()) {

            cout << a << " and " << b
                 << " are directly connected.\n";
        }
        else {
            cout << a << " and " << b
                 << " are not directly connected.\n";
        }
    }

    // 6. Find shortest path using BFS
    void shortestPath(string start, string destination) {

        if (network.find(start) == network.end() ||
            network.find(destination) == network.end()) {

            cout << "Computer not found!\n";
            return;
        }

        queue<string> q;

        map<string, string> parent;
        map<string, bool> visited;

        q.push(start);
        visited[start] = true;

        bool found = false;

        while (!q.empty()) {

            string current = q.front();
            q.pop();

            if (current == destination) {
                found = true;
                break;
            }

            for (string neighbor : network[current]) {

                if (!visited[neighbor]) {

                    visited[neighbor] = true;
                    parent[neighbor] = current;

                    q.push(neighbor);
                }
            }
        }

        if (!found) {
            cout << "No path exists between these computers.\n";
            return;
        }

        vector<string> path;

        string current = destination;

        while (current != start) {

            path.push_back(current);
            current = parent[current];
        }

        path.push_back(start);

        reverse(path.begin(), path.end());

        cout << "\nShortest Path:\n";

        for (int i = 0; i < path.size(); i++) {

            cout << path[i];

            if (i != path.size() - 1) {
                cout << " -> ";
            }
        }

        cout << "\nTotal connections: "
             << path.size() - 1 << endl;
    }

    // 7. Remove computer
    void removeComputer(string name) {

        if (network.find(name) == network.end()) {
            cout << "Computer does not exist!\n";
            return;
        }

        // Remove computer from other adjacency lists
        for (auto &computer : network) {

            vector<string> &connections = computer.second;

            connections.erase(
                remove(connections.begin(),
                       connections.end(), name),
                connections.end()
            );
        }

        // Remove computer from graph
        network.erase(name);

        cout << name << " removed successfully!\n";
    }

    // 8. Display all computers
    void displayComputers() {

        if (network.empty()) {
            cout << "No computers available!\n";
            return;
        }

        cout << "\nAvailable Computers:\n";

        for (auto computer : network) {
            cout << "- " << computer.first << endl;
        }
    }
};


// MAIN FUNCTION
int main() {

    NetworkSimulator simulator;

    int choice;

    string name1, name2;

    do {

        cout << "\n=================================\n";
        cout << "     COMPUTER NETWORK SIMULATOR\n";
        cout << "=================================\n";

        cout << "1. Add Computer\n";
        cout << "2. Connect Computers\n";
        cout << "3. Display Network Topology\n";
        cout << "4. Search Computer\n";
        cout << "5. Check Connection\n";
        cout << "6. Find Shortest Path\n";
        cout << "7. Remove Computer\n";
        cout << "8. Display All Computers\n";
        cout << "9. Exit\n";

        cout << "\nEnter your choice: ";

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input!\n";
            continue;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (choice) {

        case 1:

            cout << "Enter computer name: ";
            getline(cin, name1);

            simulator.addComputer(name1);
            break;

        case 2:

            cout << "Enter first computer: ";
            getline(cin, name1);

            cout << "Enter second computer: ";
            getline(cin, name2);

            simulator.connectComputers(name1, name2);
            break;

        case 3:

            simulator.displayNetwork();
            break;

        case 4:

            cout << "Enter computer name: ";
            getline(cin, name1);

            simulator.searchComputer(name1);
            break;

        case 5:

            cout << "Enter first computer: ";
            getline(cin, name1);

            cout << "Enter second computer: ";
            getline(cin, name2);

            simulator.checkConnection(name1, name2);
            break;

        case 6:

            cout << "Enter starting computer: ";
            getline(cin, name1);

            cout << "Enter destination computer: ";
            getline(cin, name2);

            simulator.shortestPath(name1, name2);
            break;

        case 7:

            cout << "Enter computer to remove: ";
            getline(cin, name1);

            simulator.removeComputer(name1);
            break;

        case 8:

            simulator.displayComputers();
            break;

        case 9:

            cout << "Exiting Network Simulator...\n";
            break;

        default:

            cout << "Invalid choice! Try again.\n";
        }

    } while (choice != 9);

    return 0;
}
