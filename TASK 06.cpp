#include<iostream>
using namespace std;

class Node
{
public:
    int data;
    Node* next;
    Node* prev;

    Node(int value)
    {
        data = value;
        next = NULL;
        prev = NULL;
    }
};

class DoublyLinkedList
{
private:
    Node* head;

public:
    DoublyLinkedList()
    {
        head = NULL;
    }

    // ================= PRINT FORWARD =================

    void printForward(Node* temp)
    {
        if (temp == NULL)
        {
            return;
        }

        cout << temp->data << " ";
        printForward(temp->next);
    }

    // ================= PRINT REVERSE =================

    void printReverse(Node* temp)
    {
        if (temp == NULL)
        {
            return;
        }

        cout << temp->data << " ";
        printReverse(temp->prev);
    }

    // Get last node recursively
    Node* getLast(Node* temp)
    {
        if (temp == NULL || temp->next == NULL)
        {
            return temp;
        }

        return getLast(temp->next);
    }

    void displayForward()
    {
        cout << "Forward: ";

        if (head == NULL)
        {
            cout << "List is empty";
        }
        else
        {
            printForward(head);
        }

        cout << endl;
    }

    void displayReverse()
    {
        cout << "Reverse: ";

        if (head == NULL)
        {
            cout << "List is empty";
        }
        else
        {
            Node* last = getLast(head);
            printReverse(last);
        }

        cout << endl;
    }

    // ================= INSERT AT BEGINNING =================

    Node* insertBeginning(Node* temp, int value)
    {
        Node* newNode = new Node(value);

        newNode->next = temp;

        if (temp != NULL)
        {
            temp->prev = newNode;
        }

        return newNode;
    }

    void insertAtBeginning(int value)
    {
        head = insertBeginning(head, value);

        cout << "After inserting at beginning:" << endl;
        displayForward();
    }

    // ================= INSERT AT END =================

    Node* insertEnd(Node* temp, int value)
    {
        if (temp == NULL)
        {
            Node* newNode = new Node(value);
            return newNode;
        }

        temp->next = insertEnd(temp->next, value);

        temp->next->prev = temp;

        return temp;
    }

    void insertAtEnd(int value)
    {
        head = insertEnd(head, value);

        cout << "After inserting at end:" << endl;
        displayForward();
    }

    // ================= INSERT AT POSITION =================

    Node* insertPosition(Node* temp, int value, int pos)
    {
        if (pos < 1)
        {
            return temp;
        }

        if (pos == 1)
        {
            Node* newNode = new Node(value);

            newNode->next = temp;

            if (temp != NULL)
            {
                temp->prev = newNode;
            }

            return newNode;
        }

        if (temp == NULL)
        {
            cout << "Invalid Position!" << endl;
            return temp;
        }

        temp->next = insertPosition(temp->next, value, pos - 1);

        if (temp->next != NULL)
        {
            temp->next->prev = temp;
        }

        return temp;
    }

    void insertAtPosition(int value, int pos)
    {
        head = insertPosition(head, value, pos);

        cout << "After inserting at position " << pos << ":" << endl;
        displayForward();
    }

    // ================= DELETE BY VALUE =================

    Node* deleteByValue(Node* temp, int value)
    {
        if (temp == NULL)
        {
            return NULL;
        }

        if (temp->data == value)
        {
            Node* deleteNode = temp;
            temp = temp->next;

            if (temp != NULL)
            {
                temp->prev = deleteNode->prev;
            }

            delete deleteNode;
            return temp;
        }

        temp->next = deleteByValue(temp->next, value);

        if (temp->next != NULL)
        {
            temp->next->prev = temp;
        }

        return temp;
    }

    void deleteValue(int value)
    {
        head = deleteByValue(head, value);

        cout << "After deleting value " << value << ":" << endl;
        displayForward();
    }

    // ================= DELETE AT POSITION =================

    Node* deletePosition(Node* temp, int pos)
    {
        if (temp == NULL)
        {
            cout << "Invalid Position!" << endl;
            return NULL;
        }

        if (pos == 1)
        {
            Node* deleteNode = temp;
            temp = temp->next;

            if (temp != NULL)
            {
                temp->prev = NULL;
            }

            delete deleteNode;
            return temp;
        }

        temp->next = deletePosition(temp->next, pos - 1);

        if (temp->next != NULL)
        {
            temp->next->prev = temp;
        }

        return temp;
    }

    void deleteAtPosition(int pos)
    {
        head = deletePosition(head, pos);

        cout << "After deleting position " << pos << ":" << endl;
        displayForward();
    }

    // ================= SEARCH =================

    int searchRecursive(Node* temp, int value, int pos)
    {
        if (temp == NULL)
        {
            return -1;
        }

        if (temp->data == value)
        {
            return pos;
        }

        return searchRecursive(temp->next, value, pos + 1);
    }

    void search(int value)
    {
        int result = searchRecursive(head, value, 1);

        if (result == -1)
        {
            cout << value << " not found in list." << endl;
        }
        else
        {
            cout << value << " found at position: " << result << endl;
        }
    }

    // ================= PALINDROME CHECK =================

    bool palindromeRecursive(Node* left, Node* right)
    {
        // Base cases
        if (left == NULL || right == NULL)
        {
            return true;
        }

        if (left == right)
        {
            return true;
        }

        if (left->prev == right)
        {
            return true;
        }

        if (left->data != right->data)
        {
            return false;
        }

        return palindromeRecursive(left->next, right->prev);
    }

    bool isPalindrome()
    {
        Node* last = getLast(head);

        return palindromeRecursive(head, last);
    }
};

// ================= MAIN FUNCTION =================

int main()
{
    DoublyLinkedList list;

    // Insertions
    list.insertAtBeginning(1);
    list.insertAtEnd(2);
    list.insertAtEnd(3);
    list.insertAtEnd(2);
    list.insertAtEnd(1);

    list.displayForward();
    list.displayReverse();

    // Search
    list.search(3);
    list.search(10);

    // Insert at position
    list.insertAtPosition(100, 3);

    // Delete operations
    list.deleteValue(100);
    list.deleteAtPosition(2);

    // Palindrome check
    if (list.isPalindrome())
    {
        cout << "The list is Palindrome." << endl;
    }
    else
    {
        cout << "The list is NOT Palindrome." << endl;
    }

    return 0;
}