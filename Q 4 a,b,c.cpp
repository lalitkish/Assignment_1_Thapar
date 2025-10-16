//QUESTION 4A
// #include <iostream>
// using namespace std;

// void reverseArray(int arr[], int n) {
//     int left = 0, right = n - 1;
//     while (left < right) {
//         swap(arr[left], arr[right]);
//         left++;
//         right--;
//     }
// }

// void printArray(int arr[], int n) {
//     for (int i = 0; i < n; i++)
//         cout << arr[i] << " ";
//     cout << endl;
// }

// int main() {
//     int n;
//     cout << "Enter size of array: ";
//     cin >> n;

//     int arr[n];
//     cout << "Enter " << n << " elements:\n";
//     for (int i = 0; i < n; i++) cin >> arr[i];

//     cout << "Original Array: ";
//     printArray(arr, n);

//     reverseArray(arr, n);

//     cout << "Reversed Array: ";
//     printArray(arr, n);

//     return 0;
// }

//QUESTION 4B
// #include <iostream>
// using namespace std;

// int main() {
//     int r1, c1, r2, c2;
//     cout << "Enter rows and cols of first matrix: ";
//     cin >> r1 >> c1;
//     cout << "Enter rows and cols of second matrix: ";
//     cin >> r2 >> c2;

//     if (c1 != r2) {
//         cout << "Matrix multiplication not possible!" << endl;
//         return 0;
//     }

//     int A[r1][c1], B[r2][c2], C[r1][c2] = {0};

//     cout << "Enter elements of first matrix:\n";
//     for (int i = 0; i < r1; i++)
//         for (int j = 0; j < c1; j++)
//             cin >> A[i][j];

//     cout << "Enter elements of second matrix:\n";
//     for (int i = 0; i < r2; i++)
//         for (int j = 0; j < c2; j++)
//             cin >> B[i][j];

//     // Multiplication
//     for (int i = 0; i < r1; i++) {
//         for (int j = 0; j < c2; j++) {
//             C[i][j] = 0;
//             for (int k = 0; k < c1; k++) {
//                 C[i][j] += A[i][k] * B[k][j];
//             }
//         }
//     }

//     cout << "Resultant Matrix:\n";
//     for (int i = 0; i < r1; i++) {
//         for (int j = 0; j < c2; j++) {
//             cout << C[i][j] << " ";
//         }
//         cout << endl;
//     }

//     return 0;
// }


//QESTION 4C
#include <iostream>
using namespace std;

int main() {
    const int MAX = 100; // maximum allowed size
    int A[MAX][MAX], T[MAX][MAX];
    int r, c;

    cout << "Enter rows and columns: ";
    cin >> r >> c;

    cout << "Enter matrix elements:\n";
    for (int i = 0; i < r; i++) {
        for (int j = 0; j < c; j++) {
            cin >> A[i][j];
        }
    }

    // Transpose
    for (int i = 0; i < r; i++) {
        for (int j = 0; j < c; j++) {
            T[j][i] = A[i][j];
        }
    }

    cout << "Transpose Matrix:\n";
    for (int i = 0; i < c; i++) {
        for (int j = 0; j < r; j++) {
            cout << T[i][j] << " ";
        }
        cout << endl;
    }

    return 0;
}