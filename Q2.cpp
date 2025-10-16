#include <iostream>
using namespace std;

void printArray(int *arr, int n) {
    cout << "\nArray Elements: ";
    for (int i = 0; i < n; i++)
        cout << arr[i] << " ";
    cout << "\n";
}

void inputArray(int *arr, int n) {
    for (int i = 0; i < n; i++) {
        cout << "Value " << (i + 1) << ": ";
        cin >> arr[i];
    }
}

void shiftLeft(int *arr, int start, int n) {
    for (int i = start; i < n - 1; i++) {
        arr[i] = arr[i + 1];
    }
}

int uniqueFilter(int *arr, int n) {
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            if (arr[i] == arr[j]) {
                shiftLeft(arr, j, n);
                n--;
                j--; // stay at same index after shifting
            }
        }
    }
    return n;
}

int main() {
    int *data, len;
    cout << "Enter number of elements: ";
    cin >> len;

    data = new int[len];
    inputArray(data, len);

    cout << "\nOriginal Array:";
    printArray(data, len);

    len = uniqueFilter(data, len);

    cout << "\nAfter Removing Duplicates:";
    printArray(data, len);

    return 0;
}