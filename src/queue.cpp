#include <iostream>
using namespace std;

struct QueueNode
{
    int data;
    QueueNode *next;
};

QueueNode *frontQ = nullptr, *rearQ = nullptr;

void enqueue(int x)
{
    QueueNode *newNode = new QueueNode{x, nullptr};
    if (!rearQ)
    {
        frontQ = rearQ = newNode;
    }
    else
    {
        rearQ->next = newNode;
        rearQ = newNode;
    }
    cout << "\nEnqueued " << x;
}

void dequeue()
{
    if (!frontQ)
    {
        cout << "\nQueue Empty!";
        return;
    }
    cout << "\nDequeued: " << frontQ->data;
    QueueNode *t = frontQ;
    frontQ = frontQ->next;
    if (!frontQ)
        rearQ = nullptr;
    delete t;
}

void displayQueue()
{
    if (!frontQ)
    {
        cout << "\nQueue Empty!";
        return;
    }
    cout << "\nQueue:";
    QueueNode *temp = frontQ;
    while (temp)
    {
        cout << " [" << temp->data << "]";
        temp = temp->next;
    }
}

void front()
{
    cout << "\nQueue front: " << frontQ->data;
}

void queueMenu()
{
    int choice, val;
    while (true)
    {
        cout << "\n--- QUEUE MENU ---";
        cout << "\n1. Enqueue";
        cout << "\n2. Dequeue";
        cout << "\n3. Display";
        cout << "\n4. Front";
        cout << "\n0. Back";
        cout << "\nEnter choice: ";
        cin >> choice;

        if (choice == 1)
        {
            cout << "Enter value: ";
            cin >> val;
            enqueue(val);
        }
        else if (choice == 2)
            dequeue();
        else if (choice == 3)
            displayQueue();
        else if (choice == 4)
            front();
        else
            return;
    }
}