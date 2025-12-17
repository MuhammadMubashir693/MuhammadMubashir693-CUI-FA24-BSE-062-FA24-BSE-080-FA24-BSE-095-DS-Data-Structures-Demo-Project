#include <vector>
#include <iostream>
#include <limits>
using namespace std;

void bubbleSort(vector<int>& arr) {
    int n = arr.size();
    bool swapped;
  
    for (int i = 0; i < n - 1; i++) {
        swapped = false;
        for (int j = 0; j < n - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                swap(arr[j], arr[j + 1]);
                swapped = true;
            }
        }
      
        if (!swapped)
            break;
    }
}

void displayArray(const vector<int>& arr) {
    cout << "[";
    for (size_t i = 0; i < arr.size(); ++i) {
        cout << arr[i];
        if (i + 1 < arr.size()) cout << ", ";
    }
    cout << "]\n";
}

void bubbleSortMenu() {
    int n;
    cout << "\n--- BUBBLE SORT MENU ---" << endl;
    cout << "Enter array size: ";
    if (!(cin >> n) || n <= 0) {
        cout << "Invalid size. Returning to main menu." << endl;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    vector<int> arr(n);
    cout << "Enter " << n << " integers (space or newline separated):\n";
    for (int i = 0; i < n; ++i) {
        cin >> arr[i];
    }

    cout << "Original array: ";
    displayArray(arr);
    bubbleSort(arr);
    cout << "Sorted array:   ";
    displayArray(arr);
}