#include <iostream>
using namespace std;

void showArray(int *arr, int n) {
    cout << "\n--- Array Contents ---\n";
    for (int i = 0; i < n; i++)
        cout << arr[i] << " ";
    cout << "\n";
}

void copyArray(int *src, int *dest, int n) {
    for (int i = 0; i < n; i++)
        dest[i] = src[i];
}

int* insertElement(int *arr, int n) {
    int value, pos;
    cout << "Enter value and position to insert: ";
    cin >> value >> pos;

    int *updated = new int[n + 1];
    copyArray(arr, updated, n);

    for (int i = n; i >= pos; i--)
        updated[i + 1] = updated[i];

    updated[pos] = value;
    return updated;
}

void deleteByIndex(int *arr, int n) {
    int idx;
    cout << "Enter position to remove: ";
    cin >> idx;
    for (int i = idx; i < n; i++)
        arr[i] = arr[i + 1];
}

int searchLinear(int *arr, int n, int key) {
    for (int i = 0; i < n; i++) {
        if (arr[i] == key)
            return i;
    }
    return -1;
}

void deleteByValue(int *arr, int n) {
    int key;
    cout << "Enter value to remove: ";
    cin >> key;
    int pos = searchLinear(arr, n, key);
    if (pos != -1) {
        for (int i = pos; i < n; i++)
            arr[i] = arr[i + 1];
    }
}

void removeElement(int *arr, int n) {
    int choice;
    cout << "\nDelete Options:\n1. Remove by position\n2. Remove by value\nChoice: ";
    cin >> choice;
    if (choice == 1)
        deleteByIndex(arr, n);
    else if (choice == 2)
        deleteByValue(arr, n);
    else
        cout << "Invalid option.\n";
}

int main() {
    int option = -1;
    int n = 0;
    int *arr = nullptr;

    cout << "---- MENU ----\n"
         << "1. Create Array\n"
         << "2. Show Array\n"
         << "3. Insert Element\n"
         << "4. Remove Element\n"
         << "5. Find Element\n"
         << "6. Exit\n";

    while (option != 6) {
        cout << "\nEnter option: ";
        cin >> option;

        switch (option) {
        case 1:
            cout << "Enter array size: ";
            cin >> n;
            arr = new int[n];
            for (int i = 0; i < n; i++) {
                cout << "Value " << (i + 1) << ": ";
                cin >> arr[i];
            }
            break;

        case 2:
            showArray(arr, n);
            break;

        case 3:
            arr = insertElement(arr, n);
            n++;
            break;

        case 4:
            removeElement(arr, n);
            n--;
            break;

        case 5: {
            int key;
            cout << "Enter value to search: ";
            cin >> key;
            int pos = searchLinear(arr, n, key);
            if (pos != -1)
                cout << "Found at index: " << pos << "\n";
            else
                cout << "Value not in array\n";
            break;
        }

        case 6:
            cout << "Exiting program...\n";
            break;

        default:
            cout << "Invalid input. Try again.\n";
            break;
        }
    }

    return 0;
}