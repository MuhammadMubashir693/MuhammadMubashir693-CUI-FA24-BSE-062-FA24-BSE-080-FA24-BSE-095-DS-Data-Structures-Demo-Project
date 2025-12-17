#include <iostream>
using namespace std;

struct StackNode
{
    int data;
    StackNode *next;
};

StackNode *topNode = nullptr;

void push(int x)
{
    StackNode *newNode = new StackNode{x, topNode};
    topNode = newNode;
    cout << "\nPushed " << x;
}

void pop()
{
    if (!topNode)
    {
        cout << "\nStack Empty!";
        return;
    }
    cout << "\nPopped: " << topNode->data;
    StackNode *t = topNode;
    topNode = topNode->next;
    delete t;
}

void displayStack()
{
    if (!topNode)
    {
        cout << "\nStack Empty!";
        return;
    }
    cout << "\nStack:";
    StackNode *temp = topNode;
    while (temp)
    {
        cout << " [" << temp->data << "]";
        temp = temp->next;
    }
}

void top()
{
    cout << "\nStack top: " << topNode->data;
}

void stackMenu()
{
    int choice, val;
    while (true)
    {
        cout << "\n--- STACK MENU ---";
        cout << "\n1. Push";
        cout << "\n2. Pop";
        cout << "\n3. Display";
        cout << "\n4. Top";
        cout << "\n0. Back";
        cout << "\nEnter choice: ";
        cin >> choice;

        if (choice == 1)
        {
            cout << "Enter value: ";
            cin >> val;
            push(val);
        }
        else if (choice == 2)
            pop();
        else if (choice == 3)
            displayStack();
        else if (choice == 4)
            top();
        else
            return;
    }
}