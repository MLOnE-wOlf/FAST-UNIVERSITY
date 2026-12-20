
#include <iostream>
#include <algorithm>
#include <limits>
#include <cstdlib>
using namespace std;

class AVL
{
private:

    // NODE CLASS
    class Node
    {
    public:
        int data;
        int height;
        Node* left;
        Node* right;

        Node(int val)
        {
            data = val;
            height = 0;
            left = nullptr;
            right = nullptr;
        }
    };

    Node* root;
    int choice;

    // =====================================
    // HEIGHT AND BALANCE FACTOR
    // =====================================

    int getHeight(Node* root)
    {
        if (root == nullptr)
            return -1;

        return root->height;
    }

    void updateHeight(Node* root)
    {
        if (root == nullptr)
            return;

        root->height = 1 + max(
            getHeight(root->left),
            getHeight(root->right)
        );
    }

    int getBalance(Node* root)
    {
        if (root == nullptr)
            return 0;

        return getHeight(root->left)
             - getHeight(root->right);
    }

    // =====================================
    // ROTATIONS
    // =====================================

    // Right Rotation (LL)
    Node* rightRotate(Node* root)
    {
        Node* temp = root->left;
        Node* tempRight = temp->right;

        temp->right = root;
        root->left = tempRight;

        updateHeight(root);
        updateHeight(temp);

        return temp;
    }

    // Left Rotation (RR)
    Node* leftRotate(Node* root)
    {
        Node* temp = root->right;
        Node* tempLeft = temp->left;

        temp->left = root;
        root->right = tempLeft;

        updateHeight(root);
        updateHeight(temp);

        return temp;
    }

    // =====================================
    // BALANCING
    // =====================================

    Node* balanceNode(Node* root)
    {
        if (root == nullptr)
            return nullptr;

        updateHeight(root);

        int balance = getBalance(root);

        // LL Case
        if (balance > 1 && getBalance(root->left) >= 0)
            return rightRotate(root);

        // LR Case
        if (balance > 1 && getBalance(root->left) < 0)
        {
            root->left = leftRotate(root->left);
            return rightRotate(root);
        }

        // RR Case
        if (balance < -1 && getBalance(root->right) <= 0)
            return leftRotate(root);

        // RL Case
        if (balance < -1 && getBalance(root->right) > 0)
        {
            root->right = rightRotate(root->right);
            return leftRotate(root);
        }

        return root;
    }

    // =====================================
    // INSERTION
    // =====================================

    Node* insertNode(Node* root, int val, bool& duplicate)
    {
        if (root == nullptr)
            return new Node(val);

        if (val < root->data)
            root->left = insertNode(root->left, val, duplicate);

        else if (val > root->data)
            root->right = insertNode(root->right, val, duplicate);

        else
        {
            duplicate = true;
            return root;
        }

        return balanceNode(root);
    }

    // =====================================
    // MINIMUM AND MAXIMUM
    // =====================================

    Node* findMinNode(Node* root)
    {
        if (root == nullptr)
            return nullptr;

        while (root->left != nullptr)
            root = root->left;

        return root;
    }

    Node* findMaxNode(Node* root)
    {
        if (root == nullptr)
            return nullptr;

        while (root->right != nullptr)
            root = root->right;

        return root;
    }

    // =====================================
    // DELETION
    // =====================================

    Node* deleteNode(Node* root, int val, bool& deleted)
    {
        if (root == nullptr)
            return nullptr;

        if (val < root->data)
            root->left = deleteNode(root->left, val, deleted);

        else if (val > root->data)
            root->right = deleteNode(root->right, val, deleted);

        else
        {
            deleted = true;

            // Case 1: No children
            if (root->left == nullptr && root->right == nullptr)
            {
                delete root;
                return nullptr;
            }

            // Case 2: Only right child
            if (root->left == nullptr)
            {
                Node* temp = root->right;
                delete root;
                return temp;
            }

            // Case 2: Only left child
            if (root->right == nullptr)
            {
                Node* temp = root->left;
                delete root;
                return temp;
            }

            // Case 3: Two children
            Node* temp = findMinNode(root->right);

            root->data = temp->data;

            bool ignored = false;

            root->right = deleteNode(
                root->right, temp->data, ignored
            );
        }

        return balanceNode(root);
    }

    // =====================================
    // SEARCHING
    // =====================================

    bool searchNode(Node* root, int val)
    {
        if (root == nullptr)
            return false;

        if (root->data == val)
            return true;

        if (val < root->data)
            return searchNode(root->left, val);

        return searchNode(root->right, val);
    }

    // =====================================
    // LEVEL ORDER TRAVERSAL
    // =====================================

    void printGivenLevel(Node* root, int level)
    {
        if (root == nullptr)
            return;

        if (level == 0)
        {
            cout << root->data << " ";
        }
        else
        {
            printGivenLevel(root->left, level - 1);
            printGivenLevel(root->right, level - 1);
        }
    }

    void levelOrder(Node* root)
    {
        int h = getHeight(root);

        for (int i = 0; i <= h; i++)
        {
            printGivenLevel(root, i);
            cout << endl;
        }
    }

    // =====================================
    // COUNTING NODES
    // =====================================

    int countNodes(Node* root)
    {
        if (root == nullptr)
            return 0;

        return 1 + countNodes(root->left)
                 + countNodes(root->right);
    }

    int countLeafNodes(Node* root)
    {
        if (root == nullptr)
            return 0;

        if (root->left == nullptr && root->right == nullptr)
            return 1;

        return countLeafNodes(root->left)
             + countLeafNodes(root->right);
    }

    int countInternalNodes(Node* root)
    {
        if (root == nullptr)
            return 0;

        if (root->left == nullptr && root->right == nullptr)
            return 0;

        return 1 + countInternalNodes(root->left)
                 + countInternalNodes(root->right);
    }

    int countOneChildNodes(Node* root)
    {
        if (root == nullptr)
            return 0;

        int count = 0;

        if ((root->left == nullptr && root->right != nullptr) ||
            (root->left != nullptr && root->right == nullptr))
        {
            count = 1;
        }

        return count + countOneChildNodes(root->left)
                     + countOneChildNodes(root->right);
    }

    int countTwoChildNodes(Node* root)
    {
        if (root == nullptr)
            return 0;

        int count = 0;

        if (root->left != nullptr && root->right != nullptr)
            count = 1;

        return count + countTwoChildNodes(root->left)
                     + countTwoChildNodes(root->right);
    }

    // =====================================
    // DEPTH AND DIAMETER
    // =====================================

    // Maximum depth measured in nodes
    int maxDepth(Node* root)
    {
        if (root == nullptr)
            return 0;

        return 1 + max(
            maxDepth(root->left),
            maxDepth(root->right)
        );
    }

    // Helper for diameter
    int diameterHelper(Node* root, int& diameter)
    {
        if (root == nullptr)
            return -1;

        int leftHeight = diameterHelper(root->left, diameter);
        int rightHeight = diameterHelper(root->right, diameter);

        diameter = max(
            diameter,
            leftHeight + rightHeight + 2
        );

        return 1 + max(leftHeight, rightHeight);
    }

    int calculateDiameter(Node* root)
    {
        int diameter = 0;

        diameterHelper(root, diameter);

        return diameter;
    }

    // =====================================
    // VALIDATE AVL TREE
    // =====================================

    bool validateHelper(
        Node* root,
        long long minValue,
        long long maxValue,
        int& actualHeight
    )
    {
        if (root == nullptr)
        {
            actualHeight = -1;
            return true;
        }

        if (root->data <= minValue || root->data >= maxValue)
            return false;

        int leftHeight, rightHeight;

        if (!validateHelper(
            root->left, minValue, root->data, leftHeight))
            return false;

        if (!validateHelper(
            root->right, root->data, maxValue, rightHeight))
            return false;

        actualHeight = 1 + max(leftHeight, rightHeight);

        return abs(leftHeight - rightHeight) <= 1 &&
               root->height == actualHeight;
    }

    bool validateAVL(Node* root)
    {
        int actualHeight;

        return validateHelper(
            root,
            numeric_limits<long long>::lowest(),
            numeric_limits<long long>::max(),
            actualHeight
        );
    }

    // =====================================
    // KTH SMALLEST
    // =====================================

    void kthSmallestHelper(
        Node* root, int k, int& count,
        bool& found, int& answer)
    {
        if (root == nullptr || found)
            return;

        kthSmallestHelper(root->left, k, count, found, answer);

        if (found)
            return;

        count++;

        if (count == k)
        {
            answer = root->data;
            found = true;
            return;
        }

        kthSmallestHelper(root->right, k, count, found, answer);
    }

    // =====================================
    // KTH LARGEST
    // =====================================

    void kthLargestHelper(
        Node* root, int k, int& count,
        bool& found, int& answer)
    {
        if (root == nullptr || found)
            return;

        kthLargestHelper(root->right, k, count, found, answer);

        if (found)
            return;

        count++;

        if (count == k)
        {
            answer = root->data;
            found = true;
            return;
        }

        kthLargestHelper(root->left, k, count, found, answer);
    }

    // =====================================
    // RANGE SEARCH
    // =====================================

    void rangeSearch(Node* root, int low, int high)
    {
        if (root == nullptr)
            return;

        if (root->data > low)
            rangeSearch(root->left, low, high);

        if (root->data >= low && root->data <= high)
            cout << root->data << " ";

        if (root->data < high)
            rangeSearch(root->right, low, high);
    }

    // =====================================
    // PREDECESSOR AND SUCCESSOR
    // =====================================

    Node* predecessor(Node* root, int val)
    {
        Node* result = nullptr;

        while (root != nullptr)
        {
            if (val > root->data)
            {
                result = root;
                root = root->right;
            }
            else
            {
                root = root->left;
            }
        }

        return result;
    }

    Node* successor(Node* root, int val)
    {
        Node* result = nullptr;

        while (root != nullptr)
        {
            if (val < root->data)
            {
                result = root;
                root = root->left;
            }
            else
            {
                root = root->right;
            }
        }

        return result;
    }

    // =====================================
    // DISPLAY TREE
    // =====================================

    void displayTree(Node* root, int space)
    {
        if (root == nullptr)
            return;

        space += 6;

        displayTree(root->right, space);

        cout << endl;

        for (int i = 6; i < space; i++)
            cout << " ";

        cout << root->data
             << " (h=" << root->height << ")"
             << endl;

        displayTree(root->left, space);
    }

    // Display balance factors
    void displayBalanceFactors(Node* root)
    {
        if (root == nullptr)
            return;

        displayBalanceFactors(root->left);

        cout << "Node: " << root->data
             << " | BF: " << getBalance(root)
             << endl;

        displayBalanceFactors(root->right);
    }

    // =====================================
    // DELETE ENTIRE TREE
    // =====================================

    void deleteTree(Node* root)
    {
        if (root == nullptr)
            return;

        deleteTree(root->left);
        deleteTree(root->right);

        delete root;
    }

    // =====================================
    // MENU
    // =====================================

    void displayMenu()
    {
        cout << "\n========== AVL TREE MENU ==========\n";
        cout << "1. Insert Node\n";
        cout << "2. Delete Node\n";
        cout << "3. Search Node\n";
        cout << "4. Level Order Traversal\n";
        cout << "5. Find Minimum\n";
        cout << "6. Find Maximum\n";
        cout << "7. Count Total Nodes\n";
        cout << "8. Count Leaf Nodes\n";
        cout << "9. Count Internal Nodes\n";
        cout << "10. Count Nodes with One Child\n";
        cout << "11. Count Nodes with Two Children\n";
        cout << "12. Maximum Depth\n";
        cout << "13. Diameter\n";
        cout << "14. Validate AVL\n";
        cout << "15. Kth Smallest\n";
        cout << "16. Kth Largest\n";
        cout << "17. Range Search\n";
        cout << "18. Predecessor\n";
        cout << "19. Successor\n";
        cout << "20. Display Tree\n";
        cout << "21. Display Balance Factors\n";
        cout << "22. Clear Tree\n";
        cout << "0. Exit\n";
        cout << "Enter choice: ";

        cin >> choice;
    }

public:

    // =====================================
    // CONSTRUCTOR AND DESTRUCTOR
    // =====================================

    AVL()
    {
        root = nullptr;
        choice = -1;
    }

    ~AVL()
    {
        deleteTree(root);
        root = nullptr;
    }

    // =====================================
    // PUBLIC INSERTION
    // =====================================

    void insertNode(int val)
    {
        bool duplicate = false;

        root = insertNode(root, val, duplicate);

        if (duplicate)
            cout << "Duplicate values are not allowed.\n";
        else
            cout << "Node inserted successfully.\n";
    }

    // =====================================
    // PUBLIC DELETION
    // =====================================

    void deleteNode(int val)
    {
        bool deleted = false;

        root = deleteNode(root, val, deleted);

        if (deleted)
            cout << "Node deleted successfully.\n";
        else
            cout << "Value not found.\n";
    }

    // =====================================
    // PUBLIC SEARCH
    // =====================================

    void searchNode(int val)
    {
        if (searchNode(root, val))
            cout << "Value found.\n";
        else
            cout << "Value not found.\n";
    }

    // =====================================
    // PUBLIC LEVEL ORDER
    // =====================================

    void levelOrderTraversal()
    {
        if (root == nullptr)
        {
            cout << "Tree is empty.\n";
            return;
        }

        levelOrder(root);
    }

    // =====================================
    // PUBLIC MINIMUM AND MAXIMUM
    // =====================================

    void findMin()
    {
        Node* result = findMinNode(root);

        if (result == nullptr)
            cout << "Tree is empty.\n";
        else
            cout << "Minimum: " << result->data << endl;
    }

    void findMax()
    {
        Node* result = findMaxNode(root);

        if (result == nullptr)
            cout << "Tree is empty.\n";
        else
            cout << "Maximum: " << result->data << endl;
    }

    // =====================================
    // PUBLIC COUNTING FUNCTIONS
    // =====================================

    void displayTotalNodes()
    {
        cout << "Total nodes: " << countNodes(root) << endl;
    }

    void displayLeafNodes()
    {
        cout << "Leaf nodes: " << countLeafNodes(root) << endl;
    }

    void displayInternalNodes()
    {
        cout << "Internal nodes: " << countInternalNodes(root) << endl;
    }

    void displayOneChildNodes()
    {
        cout << "Nodes with one child: "
             << countOneChildNodes(root) << endl;
    }

    void displayTwoChildNodes()
    {
        cout << "Nodes with two children: "
             << countTwoChildNodes(root) << endl;
    }

    // =====================================
    // PUBLIC DEPTH AND DIAMETER
    // =====================================

    void displayMaxDepth()
    {
        cout << "Maximum depth (nodes): "
             << maxDepth(root) << endl;
    }

    void displayDiameter()
    {
        cout << "Diameter (edges): "
             << calculateDiameter(root) << endl;
    }

    // =====================================
    // PUBLIC VALIDATION
    // =====================================

    void validate()
    {
        if (validateAVL(root))
            cout << "Valid AVL tree.\n";
        else
            cout << "Not a valid AVL tree.\n";
    }

    // =====================================
    // PUBLIC KTH SMALLEST
    // =====================================

    void displayKthSmallest(int k)
    {
        if (k <= 0 || k > countNodes(root))
        {
            cout << "Invalid k value.\n";
            return;
        }

        int count = 0;
        int answer = 0;
        bool found = false;

        kthSmallestHelper(root, k, count, found, answer);

        if (found)
            cout << k << "th smallest: " << answer << endl;
    }

    // =====================================
    // PUBLIC KTH LARGEST
    // =====================================

    void displayKthLargest(int k)
    {
        if (k <= 0 || k > countNodes(root))
        {
            cout << "Invalid k value.\n";
            return;
        }

        int count = 0;
        int answer = 0;
        bool found = false;

        kthLargestHelper(root, k, count, found, answer);

        if (found)
            cout << k << "th largest: " << answer << endl;
    }

    // =====================================
    // PUBLIC RANGE SEARCH
    // =====================================

    void displayRangeSearch(int low, int high)
    {
        if (low > high)
        {
            cout << "Invalid range.\n";
            return;
        }

        cout << "Values in range: ";
        rangeSearch(root, low, high);
        cout << endl;
    }

    // =====================================
    // PUBLIC PREDECESSOR AND SUCCESSOR
    // =====================================

    void findPredecessor(int val)
    {
        Node* result = predecessor(root, val);

        if (result == nullptr)
            cout << "No predecessor found.\n";
        else
            cout << "Predecessor: " << result->data << endl;
    }

    void findSuccessor(int val)
    {
        Node* result = successor(root, val);

        if (result == nullptr)
            cout << "No successor found.\n";
        else
            cout << "Successor: " << result->data << endl;
    }

    // =====================================
    // PUBLIC DISPLAY FUNCTIONS
    // =====================================

    void displayTree()
    {
        if (root == nullptr)
        {
            cout << "Tree is empty.\n";
            return;
        }

        cout << "\nTree structure:\n";
        displayTree(root, 0);
        cout << endl;
    }

    void displayAllBalanceFactors()
    {
        if (root == nullptr)
        {
            cout << "Tree is empty.\n";
            return;
        }

        displayBalanceFactors(root);
    }

    // =====================================
    // PUBLIC CLEAR TREE
    // =====================================

    void clearTree()
    {
        deleteTree(root);
        root = nullptr;

        cout << "Tree cleared successfully.\n";
    }

    // =====================================
    // RUN MENU
    // =====================================

    void runMenu()
    {
        do
        {
            displayMenu();

            switch (choice)
            {
                case 1:
                {
                    int val;
                    cout << "Enter value: ";
                    cin >> val;
                    insertNode(val);
                    break;
                }

                case 2:
                {
                    int val;
                    cout << "Enter value to delete: ";
                    cin >> val;
                    deleteNode(val);
                    break;
                }

                case 3:
                {
                    int val;
                    cout << "Enter value to search: ";
                    cin >> val;
                    searchNode(val);
                    break;
                }

                case 4:
                    levelOrderTraversal();
                    break;

                case 5:
                    findMin();
                    break;

                case 6:
                    findMax();
                    break;

                case 7:
                    displayTotalNodes();
                    break;

                case 8:
                    displayLeafNodes();
                    break;

                case 9:
                    displayInternalNodes();
                    break;

                case 10:
                    displayOneChildNodes();
                    break;

                case 11:
                    displayTwoChildNodes();
                    break;

                case 12:
                    displayMaxDepth();
                    break;

                case 13:
                    displayDiameter();
                    break;

                case 14:
                    validate();
                    break;

                case 15:
                {
                    int k;
                    cout << "Enter k: ";
                    cin >> k;
                    displayKthSmallest(k);
                    break;
                }

                case 16:
                {
                    int k;
                    cout << "Enter k: ";
                    cin >> k;
                    displayKthLargest(k);
                    break;
                }

                case 17:
                {
                    int low, high;
                    cout << "Enter lower limit: ";
                    cin >> low;
                    cout << "Enter upper limit: ";
                    cin >> high;
                    displayRangeSearch(low, high);
                    break;
                }

                case 18:
                {
                    int val;
                    cout << "Enter value: ";
                    cin >> val;
                    findPredecessor(val);
                    break;
                }

                case 19:
                {
                    int val;
                    cout << "Enter value: ";
                    cin >> val;
                    findSuccessor(val);
                    break;
                }

                case 20:
                    displayTree();
                    break;

                case 21:
                    displayAllBalanceFactors();
                    break;

                case 22:
                    clearTree();
                    break;

                case 0:
                    cout << "Program terminated.\n";
                    break;

                default:
                    cout << "Invalid choice.\n";
            }

        } while (choice != 0);
    }
};

// =====================================
// MAIN FUNCTION
// =====================================

int main()
{
    AVL tree;

    tree.runMenu();

    return 0;
}
