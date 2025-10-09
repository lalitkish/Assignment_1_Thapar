#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

class Assignment2 {
public:

    // 1) Binary Search
    void binarySearchDemo() {
        int arr[] = {10, 20, 30, 40, 50};
        int n = 5, key = 30, low = 0, high = n - 1, mid;
        bool found = false;

        while (low <= high) {
            mid = (low + high) / 2;
            if (arr[mid] == key) {
                cout << "Element found at position: " << mid + 1 << endl;
                found = true;
                break;
            }
            else if (arr[mid] < key)
                low = mid + 1;
            else
                high = mid - 1;
        }
        if (!found) cout << "Element not found!" << endl;
    }

    //2) Bubble Sort
    void bubbleSortDemo() {
        int arr[] = {64, 34, 25, 12, 22, 11, 90};
        int n = 7;
        for (int i = 0; i < n - 1; i++) {
            for (int j = 0; j < n - i - 1; j++) {
                if (arr[j] > arr[j + 1])
                    swap(arr[j], arr[j + 1]);
            }
        }
        cout << "Sorted array: ";
        for (int i = 0; i < n; i++) cout << arr[i] << " ";
        cout << endl;
    }

    //  3)
    void missingNumberDemo() {
        int arr[] = {1, 2, 3, 5, 6};
        int n = 6; // should be 1 to 6
        int sumExpected = n * (n + 1) / 2;
        int sumActual = 0;
        for (int i = 0; i < n - 1; i++) sumActual += arr[i];
        cout << "Missing Number (Linear): " << sumExpected - sumActual << endl;

        // Binary search
        int low = 0, high = n - 2;
        while (low <= high) {
            int mid = (low + high) / 2;
            if (arr[mid] == mid + 1) low = mid + 1;
            else high = mid - 1;
        }
        cout << "Missing Number (Binary): " << low + 1 << endl;
    }

    //4)
    void stringPrograms() {
        string s1 = "Hello", s2 = "World";
        cout << "Concatenated: " << s1 + s2 << endl;

        string str = "abcdef";
        reverse(str.begin(), str.end());
        cout << "Reversed: " << str << endl;

        string v = "beautiful day", noVowels = "";
        for (char c : v)
            if (!(c=='a'||c=='e'||c=='i'||c=='o'||c=='u'||c=='A'||c=='E'||c=='I'||c=='O'||c=='U'))
                noVowels += c;
        cout << "Without vowels: " << noVowels << endl;

        string arr[] = {"pear", "apple", "banana", "mango"};
        int n = 4;
        sort(arr, arr + n);
        cout << "Alphabetically sorted: ";
        for (string x : arr) cout << x << " ";
        cout << endl;

        char ch = 'A';
        cout << "Lowercase: " << char(tolower(ch)) << endl;
    }

    // 5)
    void matrixSpaceOptimization() {
        int n = 3;
        int diag[] = {1, 2, 3};
        cout << "Diagonal Matrix stored as 1D array: ";
        for (int i = 0; i < n; i++) cout << diag[i] << " ";
        cout << endl;

        cout << "Tri-diagonal Matrix: Only store diagonals (main, upper, lower)." << endl;
        cout << "Lower/Upper Triangular and Symmetric can also be stored efficiently using 1D arrays." << endl;
    }

    // 6) Sparse Matrix 
    void sparseMatrixDemo() {
        int mat1[3][3] = {{0, 5, 0}, {0, 0, 8}, {0, 0, 0}};
        int mat2[3][3] = {{0, 1, 0}, {0, 0, 2}, {0, 0, 0}};

        // Converting to triplet
        int trip1[10][3], trip2[10][3], k1 = 1, k2 = 1;
        trip1[0][0] = 3; trip1[0][1] = 3; trip1[0][2] = 0;
        trip2[0][0] = 3; trip2[0][1] = 3; trip2[0][2] = 0;

        for (int i = 0; i < 3; i++)
            for (int j = 0; j < 3; j++) {
                if (mat1[i][j] != 0) {
                    trip1[k1][0] = i; trip1[k1][1] = j; trip1[k1][2] = mat1[i][j];
                    k1++;
                }
                if (mat2[i][j] != 0) {
                    trip2[k2][0] = i; trip2[k2][1] = j; trip2[k2][2] = mat2[i][j];
                    k2++;
                }
            }

        trip1[0][2] = k1 - 1;
        trip2[0][2] = k2 - 1;

        cout << "\nSparse Matrix 1 (Triplet):\n";
        for (int i = 0; i < k1; i++)
            cout << trip1[i][0] << " " << trip1[i][1] << " " << trip1[i][2] << endl;

        cout << "\nTranspose of Sparse Matrix 1:\n";
        for (int i = 0; i < k1; i++) swap(trip1[i][0], trip1[i][1]);
        for (int i = 0; i < k1; i++)
            cout << trip1[i][0] << " " << trip1[i][1] << " " << trip1[i][2] << endl;

        cout << "\nAddition of Sparse Matrices:\n";
        int add[10][3], k = 1;
        add[0][0] = 3; add[0][1] = 3;
        for (int i = 1; i < k1; i++)
            for (int j = 1; j < k2; j++)
                if (trip1[i][0] == trip2[j][0] && trip1[i][1] == trip2[j][1]) {
                    add[k][0] = trip1[i][0];
                    add[k][1] = trip1[i][1];
                    add[k][2] = trip1[i][2] + trip2[j][2];
                    k++;
                }
        add[0][2] = k - 1;
        for (int i = 0; i < k; i++)
            cout << add[i][0] << " " << add[i][1] << " " << add[i][2] << endl;

        cout << "\nMultiplication is possible only if column1 == row2. (Omitted for brevity)\n";
    }

    //7) 
    void countInversions() {
        int arr[] = {2, 4, 1, 3, 5};
        int n = 5, count = 0;
        for (int i = 0; i < n - 1; i++)
            for (int j = i + 1; j < n; j++)
                if (arr[i] > arr[j]) count++;
        cout << "Number of inversions: " << count << endl;
    }

    // 8)
    void countDistinctElements() {
        int arr[] = {1, 2, 2, 3, 4, 4, 5};
        int n = 7, count = 0;
        sort(arr, arr + n);
        for (int i = 0; i < n; i++)
            if (i == 0 || arr[i] != arr[i - 1]) count++;
        cout << "Total distinct elements: " << count << endl;
    }
};

int main() {
    Assignment2 a;
    a.binarySearchDemo();
    a.bubbleSortDemo();
    a.missingNumberDemo();
    a.stringPrograms();
    a.matrixSpaceOptimization();
    a.sparseMatrixDemo();
    a.countInversions();
    a.countDistinctElements();
    return 0;
}
