#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

class Assignment3 {
public:

    // 1)
    void pairsWithDifferenceK() {
        int arr[] = {1, 5, 3, 4, 2};
        int n = 5, k = 3, count = 0;

        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n; j++) {
                if (abs(arr[i] - arr[j]) == k)
                    count++;
            }
        }
        cout << "Number of pairs with difference " << k << " = " << count << endl;
    }

    //2)
    void stringSplitChallenge() {
        string s = "ababa"; 
        int n = s.length();
        bool possible = false;

       
        for (int i = 1; i < n - 1; i++) {
            for (int j = i + 1; j < n; j++) {
                string a = s.substr(0, i);
                string b = s.substr(i, j - i);
                string c = s.substr(j);

                // Checking if one of them is substring of both others
                if ((b.find(a) != string::npos && c.find(a) != string::npos) ||
                    (a.find(b) != string::npos && c.find(b) != string::npos) ||
                    (a.find(c) != string::npos && b.find(c) != string::npos)) {
                    possible = true;
                    break;
                }
            }
            if (possible) break;
        }

        if (possible) cout << "YES, it can be split as required.\n";
        else cout << "NO, such split is not possible.\n";
    }

    // 3) 
    void checkAnagram() {
        string str1 = "listen", str2 = "silent";
        if (str1.length() != str2.length()) {
            cout << "Not Anagrams\n";
            return;
        }

        sort(str1.begin(), str1.end());
        sort(str2.begin(), str2.end());

        if (str1 == str2) cout << "Anagram Strings\n";
        else cout << "Not Anagrams\n";
    }

    // 4)
    void sort012() {
        int arr[] = {0, 1, 2, 0, 1, 2, 1, 0};
        int n = 8;
        int low = 0, mid = 0, high = n - 1;

        while (mid <= high) {
            if (arr[mid] == 0)
                swap(arr[low++], arr[mid++]);
            else if (arr[mid] == 1)
                mid++;
            else
                swap(arr[mid], arr[high--]);
        }

        cout << "Sorted Array (0s,1s,2s): ";
        for (int i = 0; i < n; i++) cout << arr[i] << " ";
        cout << endl;
    }

    // 5) Duplicate 
    void duplicateTwos() {
        int arr[] = {1, 2, 3, 2, 4, 5};
        int n = 6;

        
        int possibleLength = n + count(arr, arr + n, 2);

        for (int i = n - 1; i >= 0; i--) {
            if (i + (possibleLength - n) < n)
                arr[i + (possibleLength - n)] = arr[i];

            if (arr[i] == 2) {
                possibleLength--;
                if (possibleLength - n >= 0) continue;
                if (i + (possibleLength - n) < n && i + (possibleLength - n) >= 0)
                    arr[i + (possibleLength - n)] = 2;
            }
            possibleLength--;
        }

        cout << "Array after duplicating 2s: ";
        for (int i = 0; i < n; i++) cout << arr[i] << " ";
        cout << endl;
    }
};


int main() {
    Assignment3 obj;
    obj.pairsWithDifferenceK();
    obj.stringSplitChallenge();
    obj.checkAnagram();
    obj.sort012();
    obj.duplicateTwos();
    return 0;
}