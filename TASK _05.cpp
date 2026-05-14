#include<iostream>
using namespace std;

class Node
{
public:
    int data;
    Node* next;

    Node(int value)
    {
        data = value;
        next = NULL;
    }
};

class LinkedList
{
private:
    Node* head;

public:
    LinkedList()
    {
        head = NULL;
    }

    // ================= TRAVERSAL =================

    void printList(Node* temp)
    {
        if (temp == NULL)
        {
            return;
        }

        cout << temp->data << " ";
        printList(temp->next);
    }

    void display()
    {
        if (head == NULL)
        {
            cout << "List is empty";
        }
        else
        {
            printList(head);
        }

        cout << endl;
    }

    // ================= INSERTION =================

    // Insert at beginning recursively
    Node* insertAtBeginning(Node* temp, int value)
    {
        Node* newNode = new Node(value);
        newNode->next = temp;
        return newNode;
    }

    void insertBeginning(int value)
    {
        head = insertAtBeginning(head, value);

        cout << "After inserting at beginning: ";
        display();
    }

    // Insert at end recursively
    Node* insertAtEnd(Node* temp, int value)
    {
        if (temp == NULL)
        {
            Node* newNode = new Node(value);
            return newNode;
        }

        temp->next = insertAtEnd(temp->next, value);
        return temp;
    }

    void insertEnd(int value)
    {
        head = insertAtEnd(head, value);

        cout << "After inserting at end: ";
        display();
    }

    // Insert at given position recursively
    Node* insertAtPosition(Node* temp, int value, int pos)
    {
        if (pos < 1)
        {
            return temp;
        }

        if (pos == 1)
        {
            Node* newNode = new Node(value);
            newNode->next = temp;
            return newNode;
        }

        if (temp == NULL)
        {
            cout << "Invalid Position!" << endl;
            return temp;
        }

        temp->next = insertAtPosition(temp->next, value, pos - 1);
        return temp;
    }

    void insertPosition(int value, int pos)
    {
        head = insertAtPosition(head, value, pos);

        cout << "After inserting at position " << pos << ": ";
        display();
    }

    // ================= DELETION =================

    // Delete by value recursively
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
            delete deleteNode;
            return temp;
        }

        temp->next = deleteByValue(temp->next, value);
        return temp;
    }

    void deleteValue(int value)
    {
        head = deleteByValue(head, value);

        cout << "After deleting value " << value << ": ";
        display();
    }

    // Delete at position recursively
    Node* deleteAtPosition(Node* temp, int pos)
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
            delete deleteNode;
            return temp;
        }

        temp->next = deleteAtPosition(temp->next, pos - 1);
        return temp;
    }

    void deletePosition(int pos)
    {
        head = deleteAtPosition(head, pos);

        cout << "After deleting position " << pos << ": ";
        display();
    }

    // ================= SEARCHING =================

    int searchRecursive(Node* temp, int value, int position)
    {
        if (temp == NULL)
        {
            return -1;
        }

        if (temp->data == value)
        {
            return position;
        }

        return searchRecursive(temp->next, value, position + 1);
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
};

// ================= MAIN FUNCTION =================

int main()
{
    LinkedList list;

    // Insertions
    list.insertBeginning(10);
    list.insertBeginning(5);

    list.insertEnd(20);
    list.insertEnd(30);

    list.insertPosition(15, 3);

    // Searching
    list.search(20);
    list.search(100);

    // Deletions
    list.deleteValue(15);

    list.deletePosition(2);

    return 0;
}