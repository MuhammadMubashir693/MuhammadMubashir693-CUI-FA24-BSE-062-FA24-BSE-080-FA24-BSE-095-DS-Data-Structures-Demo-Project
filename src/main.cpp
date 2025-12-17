#include <iostream>
#include "stack.h"
#include "queue.h"
#include "linkedlist.h"
#include "avl.h"
#include "heap.h"
#include "bubblesort.h"
using namespace std;

int main()
{
    int choice;
    while (true)
    {
        cout << "\n===== DATA STRUCTURE SIMULATOR =====";
        cout << "\n1. Stack";
        cout << "\n2. Queue";
        cout << "\n3. Linked List";
        cout << "\n4. AVL Tree";
        cout << "\n5. Heap";
        cout << "\n6. Bubble Sort";
        cout << "\n0. Exit";

        cout << "\nEnter choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            stackMenu();
            break;
        case 2:
            queueMenu();
            break;
        case 3:
            linkedListMenu();
            break;
        case 4:
            avlMenu();
            break;
        case 5:
            heapMenu();
            break;
        case 6:
            bubbleSortMenu();
            break;

        case 0:
            return 0;
        default:
            cout << "\nInvalid choice!";
        }
    }
}