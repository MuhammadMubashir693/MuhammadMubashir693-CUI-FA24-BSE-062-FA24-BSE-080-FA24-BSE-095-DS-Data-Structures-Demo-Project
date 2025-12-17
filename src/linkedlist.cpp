#include <iostream>

struct Node {
    int data;
    Node* next;
    Node* prev;
};

Node* head = nullptr;
Node* tail = nullptr;

void insertEnd(int val) {
    Node* n = new Node{val, nullptr, nullptr};
    if (!head) {
        head = tail = n;
    } else {
        tail->next = n;
        n->prev = tail;
        tail = n;
    }
}

void displayLL() {
    Node* temp = head;
    std::cout << "\nList: ";
    while (temp) {
        std::cout << temp->data << " ";
        temp = temp->next;
    }
}

void makeCircular() {
    if (head && tail) tail->next = head;
}

void displayCircular() {
    if (!head) { std::cout << "\nEmpty"; return; }
    Node* temp = head;
    std::cout << "\nCircular List: ";
    do {
        std::cout << temp->data << " ";
        temp = temp->next;
    } while (temp != head);
}

void linkedListMenu() {
    int choice, x;
    while (true) {
        std::cout << "\n--- LINKED LIST MENU ---";
        std::cout << "\n1. Insert at End";
        std::cout << "\n2. Display (Linear)";
        std::cout << "\n3. Make Circular";
        std::cout << "\n4. Display Circular";
        std::cout << "\n0. Back";
        std::cout << "\nEnter choice: ";
        std::cin >> choice;

        if (choice == 1) {
            std::cout << "Enter value: "; std::cin >> x; insertEnd(x);
        }
        else if (choice == 2) displayLL();
        else if (choice == 3) makeCircular();
        else if (choice == 4) displayCircular();
        else return;
    }
}
