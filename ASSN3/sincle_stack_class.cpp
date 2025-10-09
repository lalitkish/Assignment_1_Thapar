#include <iostream>
#include <stack>
#include <vector>
#include <string>
#include <cctype>
using namespace std;

class StackProblems {
    int top, capacity;
    int arr[100]; // stack using array
public:
    StackProblems() {
        top = -1;
        capacity = 100;
    }

    // (i) push
    void push(int x) {
        if (isFull()) {
            cout << "Stack Overflow\n";
            return;
        }
        arr[++top] = x;
    }

    // (ii) pop
    int pop() {
        if (isEmpty()) {
            cout << "Stack Underflow\n";
            return -1;
        }
        return arr[top--];
    }

    // (iii) isEmpty
    bool isEmpty() {
        return (top == -1);
    }

    // (iv) isFull
    bool isFull() {
        return (top == capacity - 1);
    }

    // (v) display
    void display() {
        if (isEmpty()) {
            cout << "Stack Empty\n";
            return;
        }
        for (int i = top; i >= 0; i--) {
            cout << arr[i] << " ";
        }
        cout << "\n";
    }

    // (vi) peek
    int peek() {
        if (isEmpty()) {
            cout << "Empty stack\n";
            return -1;
        }
        return arr[top];
    }

    // 2. Reverse a string using stack
    string reverseString(string s) {
        stack<char> st;
        for (char c : s) st.push(c);
        string rev = "";
        while (!st.empty()) {
            rev += st.top();
            st.pop();
        }
        return rev;
    }

    // 3. Balanced parentheses check
    bool isBalanced(string exp) {
        stack<char> st;
        for (char c : exp) {
            if (c == '(' || c == '{' || c == '[') st.push(c);
            else if (c == ')' || c == '}' || c == ']') {
                if (st.empty()) return false;
                char t = st.top(); st.pop();
                if ((c == ')' && t != '(') ||
                    (c == '}' && t != '{') ||
                    (c == ']' && t != '[')) return false;
            }
        }
        return st.empty();
    }

    // 4. Infix to Postfix
    int prec(char c) {
        if (c == '^') return 3;
        if (c == '*' || c == '/') return 2;
        if (c == '+' || c == '-') return 1;
        return -1;
    }
    string infixToPostfix(string s) {
        stack<char> st;
        string res = "";
        for (char c : s) {
            if (isalnum(c)) res += c;
            else if (c == '(') st.push(c);
            else if (c == ')') {
                while (!st.empty() && st.top() != '(') {
                    res += st.top(); st.pop();
                }
                st.pop();
            } else {
                while (!st.empty() && prec(st.top()) >= prec(c)) {
                    res += st.top(); st.pop();
                }
                st.push(c);
            }
        }
        while (!st.empty()) {
            res += st.top(); st.pop();
        }
        return res;
    }

    // 5. Evaluate Postfix
    int evalPostfix(string s) {
        stack<int> st;
        for (char c : s) {
            if (isdigit(c)) st.push(c - '0');
            else {
                int val2 = st.top(); st.pop();
                int val1 = st.top(); st.pop();
                switch (c) {
                    case '+': st.push(val1 + val2); break;
                    case '-': st.push(val1 - val2); break;
                    case '*': st.push(val1 * val2); break;
                    case '/': st.push(val1 / val2); break;
                }
            }
        }
        return st.top();
    }

    // Additional 1: Nearest Smaller Element
    vector<int> nearestSmaller(vector<int> &A) {
        stack<int> st;
        vector<int> ans;
        for (int x : A) {
            while (!st.empty() && st.top() >= x) st.pop();
            if (st.empty()) ans.push_back(-1);
            else ans.push_back(st.top());
            st.push(x);
        }
        return ans;
    }

    // Additional 2: Stack with getMin
   
    stack<long long> s;
    long long minEle;
    void pushMin(int x) {
        if (s.empty()) {
            s.push(x);
            minEle = x;
        } else {
            if (x < minEle) {
                s.push(2LL * x - minEle);
                minEle = x;
            } else s.push(x);
        }
    }
    void popMin() {
        if (s.empty()) return;
        long long t = s.top(); s.pop();
        if (t < minEle) minEle = 2LL * minEle - t;
    }
    int getMin() {
        if (s.empty()) return -1;
        return minEle;
    }

    // Additional 3: Next Greater Element
    vector<int> nextGreater(vector<int>& arr) {
        int n = arr.size();
        vector<int> ans(n, -1);
        stack<int> st;
        for (int i = n - 1; i >= 0; i--) {
            while (!st.empty() && st.top() <= arr[i]) st.pop();
            if (!st.empty()) ans[i] = st.top();
            st.push(arr[i]);
        }
        return ans;
    }

    // Additional 4: Daily Temperatures
    vector<int> dailyTemperatures(vector<int>& t) {
        int n = t.size();
        vector<int> ans(n, 0);
        stack<int> st;
        for (int i = 0; i < n; i++) {
            while (!st.empty() && t[i] > t[st.top()]) {
                int idx = st.top(); st.pop();
                ans[idx] = i - idx;
            }
            st.push(i);
        }
        return ans;
    }

    // Additional 5: Stack Sort Check
    bool canSort(vector<int> A) {
        vector<int> B;
        stack<int> S;
        int n = A.size();
        int need = 1;
        for (int i = 0; i < n; i++) {
            S.push(A[i]);
            while (!S.empty() && S.top() == need) {
                B.push_back(S.top());
                S.pop();
                need++;
            }
        }
        return (B.size() == n);
    }
};

// Main
int main() {
    StackProblems sp;
    int choice, val;
    cout << "Menu Driven Stack Program:\n";
    cout << "1.Push 2.Pop 3.Display 4.Peek 5.Exit\n";
    while (true) {
        cout << "Enter choice: ";
        cin >> choice;
        if (choice == 1) {
            cout << "Enter value: "; cin >> val;
            sp.push(val);
        } else if (choice == 2) {
            cout << "Popped: " << sp.pop() << "\n";
        } else if (choice == 3) {
            sp.display();
        } else if (choice == 4) {
            cout << "Top element: " << sp.peek() << "\n";
        } else if (choice == 5) break;
        else cout << "Invalid!\n";
    }

    // other functions
    cout << "\nReverse of DataStructure: " << sp.reverseString("DataStructure") << "\n";
    cout << "Balanced (a+b*(c+d)): " << (sp.isBalanced("(a+b*(c+d))") ? "Yes" : "No") << "\n";
    cout << "Infix to Postfix a+b*c: " << sp.infixToPostfix("a+b*c") << "\n";
    cout << "Eval Postfix 231*+9-: " << sp.evalPostfix("231*+9-") << "\n";
}
