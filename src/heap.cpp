#include <iostream>
using namespace std;

#define HSIZE 50
int heapArr[HSIZE];
int heapSize = 0;

int parent(int i) { return i / 2; }
int left(int i) { return 2 * i; }
int right(int i) { return 2 * i + 1; }

void swapVal(int &a, int &b) { int t=a; a=b; b=t; }

void heapify(int i) {
    int l = left(i), r = right(i), largest = i;
    if (l <= heapSize && heapArr[l] > heapArr[largest]) largest = l;
    if (r <= heapSize && heapArr[r] > heapArr[largest]) largest = r;

    if (largest != i) {
        swapVal(heapArr[i], heapArr[largest]);
        heapify(largest);
    }
}

void heapInsert(int val) {
    heapSize++;
    heapArr[heapSize] = val;
    int i = heapSize;

    while (i > 1 && heapArr[parent(i)] < heapArr[i]) {
        swapVal(heapArr[parent(i)], heapArr[i]);
        i = parent(i);
    }
}

void extractMax() {
    if (heapSize < 1) { cout << "\nHeap empty"; return; }

    cout << "\nRemoved: " << heapArr[1];
    heapArr[1] = heapArr[heapSize];
    heapSize--;
    heapify(1);
}

void displayHeap() {
    if (heapSize == 0) { cout << "\nHeap empty"; return; }
    cout << "\nHeap: ";
    for (int i = 1; i <= heapSize; i++) cout << heapArr[i] << " ";
}

void buildHeap() {
    cout << "\nEnter heap size: ";
    cin >> heapSize;
    cout << "Enter elements:\n";
    for (int i=1; i<=heapSize; i++) cin >> heapArr[i];
    for (int i=heapSize/2; i>=1; i--) heapify(i);
    cout << "\nHeap built successfully!";
}

void heapMenu() {
    int choice, x;
    while(true){
        cout << "\n--- HEAP MENU ---";
        cout << "\n1. Insert";
        cout << "\n2. Extract Max";
        cout << "\n3. Display";
        cout << "\n4. Build Heap";
        cout << "\n0. Back";
        cout << "\nEnter choice: ";
        cin >> choice;

        if(choice==1){
            cout<<"Enter value: "; cin>>x;
            heapInsert(x);
        }
        else if(choice==2) extractMax();
        else if(choice==3) displayHeap();
        else if(choice==4) buildHeap();
        else return;
    }
}