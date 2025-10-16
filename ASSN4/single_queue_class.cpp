#include <iostream>
#include <queue>
#include <stack>
#include <vector>
#include <string>
using namespace std;

class QueueProblems {
    int arr[100], front, rear, size, capacity;
    int carr[100], cfront, crear; // circular queue

public:
    QueueProblems(int cap = 100) {
        front = 0; rear = -1; size = 0; capacity = cap;
        cfront = 0; crear = 0;
    }

    // 1. Simple Queue operations
    void enqueue(int x) {
        if (isFull()) { cout << "Queue Full\n"; return; }
        arr[++rear] = x; size++;
    }
    int dequeue() {
        if (isEmpty()) { cout << "Queue Empty\n"; return -1; }
        int val = arr[front++]; size--;
        return val;
    }
    bool isEmpty() { return (size == 0); }
    bool isFull() { return (size == capacity); }
    void display() {
        if (isEmpty()) { cout << "Queue Empty\n"; return; }
        for (int i = front; i <= rear; i++) cout << arr[i] << " ";
        cout << "\n";
    }
    int peek() {
        if (isEmpty()) return -1;
        return arr[front];
    }

    // 2. Circular Queue operations
    void cenqueue(int x) {
        if ((crear + 1) % capacity == cfront) { cout << "Circular Queue Full\n"; return; }
        carr[crear] = x;
        crear = (crear + 1) % capacity;
    }
    int cdequeue() {
        if (cfront == crear) { cout << "Circular Queue Empty\n"; return -1; }
        int val = carr[cfront];
        cfront = (cfront + 1) % capacity;
        return val;
    }
    bool cisEmpty() { return (cfront == crear); }
    bool cisFull() { return ((crear + 1) % capacity == cfront); }
    void cdisplay() {
        if (cisEmpty()) { cout << "Circular Queue Empty\n"; return; }
        int i = cfront;
        while (i != crear) {
            cout << carr[i] << " ";
            i = (i + 1) % capacity;
        }
        cout << "\n";
    }
    int cpeek() {
        if (cisEmpty()) return -1;
        return carr[cfront];
    }

    // 3. Interleave queue
    void interleave(queue<int> &q) {
        int n = q.size();
        queue<int> firstHalf;
        for (int i = 0; i < n/2; i++) {
            firstHalf.push(q.front()); q.pop();
        }
        while (!firstHalf.empty()) {
            q.push(firstHalf.front()); firstHalf.pop();
            q.push(q.front()); q.pop();
        }
    }

    // 4. First non-repeating character
    void firstNonRepeating(string s) {
        vector<int> freq(26, 0);
        queue<char> q;
        for (char c : s) {
            freq[c - 'a']++;
            q.push(c);
            while (!q.empty() && freq[q.front() - 'a'] > 1) q.pop();
            if (q.empty()) cout << -1 << " ";
            else cout << q.front() << " ";
        }
        cout << "\n";
    }

    // 5a. Stack using two queues
    class StackTwoQ {
        queue<int> q1, q2;
    public:
        void push(int x) { q1.push(x); }
        int pop() {
            if (q1.empty()) return -1;
            while (q1.size() > 1) {
                q2.push(q1.front()); q1.pop();
            }
            int val = q1.front(); q1.pop();
            swap(q1, q2);
            return val;
        }
    };

    // 5b. Stack using one queue
    class StackOneQ {
        queue<int> q;
    public:
        void push(int x) {
            q.push(x);
            for (int i = 0; i < q.size()-1; i++) {
                q.push(q.front()); q.pop();
            }
        }
        int pop() {
            if (q.empty()) return -1;
            int val = q.front(); q.pop();
            return val;
        }
    };

    // Additional 1: Generate binary numbers 1..n
    void generateBinary(int n) {
        queue<string> q;
        q.push("1");
        for (int i = 1; i <= n; i++) {
            string s = q.front(); q.pop();
            cout << s << " ";
            q.push(s + "0");
            q.push(s + "1");
        }
        cout << "\n";
    }

    // Additional 2: Sort a queue without extra space
    void sortQueue(queue<int> &q) {
        int n = q.size();
        for (int i = 1; i <= n; i++) {
            int minIdx = -1, minVal = INT_MAX;
            for (int j = 0; j < n; j++) {
                int cur = q.front(); q.pop();
                if (cur < minVal && j < n - i) {
                    minVal = cur; minIdx = j;
                }
                q.push(cur);
            }
            for (int j = 0; j < n; j++) {
                int cur = q.front(); q.pop();
                if (j == minIdx) continue;
                q.push(cur);
            }
            q.push(minVal);
        }
    }

    // Additional 3: Can sort queue using stack
    bool checkQueueSorted(queue<int> q) {
        stack<int> st;
        int expected = 1;
        int n = q.size();
        while (!q.empty()) {
            int front = q.front(); q.pop();
            if (front == expected) expected++;
            else {
                if (!st.empty() && st.top() < front) return false;
                st.push(front);
            }
            while (!st.empty() && st.top() == expected) {
                st.pop(); expected++;
            }
        }
        return (expected - 1 == n);
    }

    // Additional 4: Number of students unable to eat lunch
    int countStudents(vector<int> students, vector<int> sandwiches) {
        queue<int> q;
        for (int s : students) q.push(s);
        int i = 0, count = 0;
        while (!q.empty() && count < q.size()) {
            if (q.front() == sandwiches[i]) {
                q.pop(); i++; count = 0;
            } else {
                q.push(q.front()); q.pop();
                count++;
            }
        }
        return q.size();
    }
};


int main() {
    QueueProblems qp(10);
    int choice, val;
    cout << "Menu for Simple Queue:\n1.Enqueue 2.Dequeue 3.Display 4.Peek 5.Exit\n";
    while (true) {
        cout << "Enter choice: "; cin >> choice;
        if (choice == 1) { cout << "Enter value: "; cin >> val; qp.enqueue(val); }
        else if (choice == 2) { cout << "Dequeued: " << qp.dequeue() << "\n"; }
        else if (choice == 3) qp.display();
        else if (choice == 4) cout << "Front: " << qp.peek() << "\n";
        else if (choice == 5) break;
    }

   
    queue<int> q; q.push(4); q.push(7); q.push(11); q.push(20); q.push(5); q.push(9);
    qp.interleave(q);
    cout << "\nInterleave: "; while(!q.empty()){ cout<<q.front()<<" "; q.pop(); } cout<<"\n";

    qp.firstNonRepeating("aabc");
    qp.generateBinary(5);
}
