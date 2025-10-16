#include <iostream>
using namespace std;

class ArrayOperations {
    int arr[50];
    int n;

public:
    ArrayOperations() { n = 0; }

    // 1. CREATE
    void create() {
        cout << "Enter number of elements: ";
        cin >> n;
        cout << "Enter elements:\n";
        for (int i = 0; i < n; i++)
            cin >> arr[i];
    }

    // 2. DISPLAY
    void display() {
        cout << "Array elements: ";
        for (int i = 0; i < n; i++)
            cout << arr[i] << " ";
        cout << endl;
    }

    // 3. INSERT
    void insert() {
        int pos, val;
        cout << "Enter position and value: ";
        cin >> pos >> val;
        if (pos < 0 || pos > n) {
            cout << "Invalid position\n";
            return;
        }
        for (int i = n; i > pos; i--)
            arr[i] = arr[i - 1];
        arr[pos] = val;
        n++;
    }

    // 4. DELETE
    void del() {
        int pos;
        cout << "Enter position to delete: ";
        cin >> pos;
        if (pos < 0 || pos >= n) {
            cout << "Invalid position\n";
            return;
        }
        for (int i = pos; i < n - 1; i++)
            arr[i] = arr[i + 1];
        n--;
    }

    // 5. LINEAR SEARCH
    void linearSearch() {
        int key, flag = 0;
        cout << "Enter element to search: ";
        cin >> key;
        for (int i = 0; i < n; i++) {
            if (arr[i] == key) {
                cout << "Found at position " << i << endl;
                flag = 1;
                break;
            }
        }
        if (!flag)
            cout << "Not found\n";
    }

    // 2️ Remove Duplicates
    void removeDuplicates() {
        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n;) {
                if (arr[i] == arr[j]) {
                    for (int k = j; k < n - 1; k++)
                        arr[k] = arr[k + 1];
                    n--;
                } else
                    j++;
            }
        }
        cout << "After removing duplicates: ";
        display();
    }

    

    // 4️ (a) Reverse elements of array
    void reverseArray() {
        for (int i = 0; i < n / 2; i++) {
            int temp = arr[i];
            arr[i] = arr[n - i - 1];
            arr[n - i - 1] = temp;
        }
        cout << "Reversed Array: ";
        display();
    }

    // 4 (b) Matrix multiplication
    void matrixMultiplication() {
        int a[10][10], b[10][10], c[10][10];
        int r1, c1, r2, c2;
        cout << "Enter rows and columns of first matrix: ";
        cin >> r1 >> c1;
        cout << "Enter rows and columns of second matrix: ";
        cin >> r2 >> c2;
        if (c1 != r2) {
            cout << "Matrix multiplication not possible.\n";
            return;
        }
        cout << "Enter first matrix:\n";
        for (int i = 0; i < r1; i++)
            for (int j = 0; j < c1; j++)
                cin >> a[i][j];
        cout << "Enter second matrix:\n";
        for (int i = 0; i < r2; i++)
            for (int j = 0; j < c2; j++)
                cin >> b[i][j];
        for (int i = 0; i < r1; i++)
            for (int j = 0; j < c2; j++) {
                c[i][j] = 0;
                for (int k = 0; k < c1; k++)
                    c[i][j] += a[i][k] * b[k][j];
            }
        cout << "Resultant Matrix:\n";
        for (int i = 0; i < r1; i++) {
            for (int j = 0; j < c2; j++)
                cout << c[i][j] << " ";
            cout << endl;
        }
    }

    // 4️ (c) Transpose of matrix
    void transposeMatrix() {
        int a[10][10], t[10][10], r, c;
        cout << "Enter rows and columns: ";
        cin >> r >> c;
        cout << "Enter matrix:\n";
        for (int i = 0; i < r; i++)
            for (int j = 0; j < c; j++)
                cin >> a[i][j];
        for (int i = 0; i < r; i++)
            for (int j = 0; j < c; j++)
                t[j][i] = a[i][j];
        cout << "Transpose:\n";
        for (int i = 0; i < c; i++) {
            for (int j = 0; j < r; j++)
                cout << t[i][j] << " ";
            cout << endl;
        }
    }

    // 5️Q5 Sum of rows and columns
    void sumRowsColumns() {
        int a[10][10], r, c;
        cout << "Enter rows and columns: ";
        cin >> r >> c;
        cout << "Enter matrix:\n";
        for (int i = 0; i < r; i++)
            for (int j = 0; j < c; j++)
                cin >> a[i][j];
        cout << "Row sums:\n";
        for (int i = 0; i < r; i++) {
            int sum = 0;
            for (int j = 0; j < c; j++)
                sum += a[i][j];
            cout << "Row " << i + 1 << ": " << sum << endl;
        }
        cout << "Column sums:\n";
        for (int j = 0; j < c; j++) {
            int sum = 0;
            for (int i = 0; i < r; i++)
                sum += a[i][j];
            cout << "Column " << j + 1 << ": " << sum << endl;
        }
    }

    // MENU DRIVER
    void menu() {
        int choice;
        do {
            cout << "\n---- MENU ----\n";
            cout << "1.CREATE\n2.DISPLAY\n3.INSERT\n4.DELETE\n5.LINEAR SEARCH\n";
            cout << "6.REMOVE DUPLICATES\n7.PREDICT OUTPUT\n8.REVERSE ARRAY\n";
            cout << "9.MATRIX MULTIPLICATION\n10.TRANSPOSE\n11.ROW/COLUMN SUM\n12.EXIT\n";
            cout << "Enter choice: ";
            cin >> choice;
            switch (choice) {
            case 1: create(); break;
            case 2: display(); break;
            case 3: insert(); break;
            case 4: del(); break;
            case 5: linearSearch(); break;
            case 6: removeDuplicates(); break;
             case 7: reverseArray(); break;
            case 8: matrixMultiplication(); break;
            case 9: transposeMatrix(); break;
            case 10: sumRowsColumns(); break;
            case 11: cout << "Exiting...\n"; break;
            default: cout << "Invalid choice\n";
            }
        } while (choice != 12);
    }
};

int main() {
    ArrayOperations obj;
    obj.menu();
    return 0;
}
