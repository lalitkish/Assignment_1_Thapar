#include <iostream>

using namespace std;


struct Node {
    int data;
    Node* next;
    Node(int val) { data = val; next = NULL; }
};

class LinkedList {
    Node* head;
public:
    LinkedList() { head = NULL; }

    // (a) Insert at beginning
    void insertAtBegin(int x) {
        Node* n = new Node(x);
        n->next = head;
        head = n;
    }

    // (b) Insert at end
    void insertAtEnd(int x) {
        Node* n = new Node(x);
        if (head == NULL) { head = n; return; }
        Node* temp = head;
        while (temp->next) temp = temp->next;
        temp->next = n;
    }

    // (c) Insert before or after specific value
    void insertBefore(int val, int x) {
        if (head == NULL) return;
        if (head->data == val) { insertAtBegin(x); return; }
        Node* temp = head;
        while (temp->next && temp->next->data != val) temp = temp->next;
        if (temp->next) {
            Node* n = new Node(x);
            n->next = temp->next;
            temp->next = n;
        }
    }
    void insertAfter(int val, int x) {
        Node* temp = head;
        while (temp && temp->data != val) temp = temp->next;
        if (temp) {
            Node* n = new Node(x);
            n->next = temp->next;
            temp->next = n;
        }
    }

    // (d) Delete from beginning
    void deleteBegin() {
        if (head == NULL) return;
        Node* temp = head;
        head = head->next;
        delete temp;
    }

    // (e) Delete from end
    void deleteEnd() {
        if (head == NULL) return;
        if (head->next == NULL) { delete head; head = NULL; return; }
        Node* temp = head;
        while (temp->next->next) temp = temp->next;
        delete temp->next;
        temp->next = NULL;
    }

    // (f) Delete specific node
    void deleteNode(int val) {
        if (head == NULL) return;
        if (head->data == val) { deleteBegin(); return; }
        Node* temp = head;
        while (temp->next && temp->next->data != val) temp = temp->next;
        if (temp->next) {
            Node* del = temp->next;
            temp->next = temp->next->next;
            delete del;
        }
    }

    // (g) Search
    void search(int val) {
        Node* temp = head;
        int pos = 1;
        while (temp) {
            if (temp->data == val) {
                cout << "Found at position " << pos << "\n";
                return;
            }
            temp = temp->next; pos++;
        }
        cout << "Not found\n";
    }

    // (h) Display
    void display() {
        Node* temp = head;
        while (temp) { cout << temp->data << " "; temp = temp->next; }
        cout << "\n";
    }

    // 2. Count and delete all occurrences of key
    void countAndDelete(int key) {
        Node* temp = head; int count = 0;
        while (temp) {
            if (temp->data == key) count++;
            temp = temp->next;
        }
        cout << "Count: " << count << "\n";
        while (head && head->data == key) { Node* del = head; head = head->next; delete del; }
        temp = head;
        while (temp && temp->next) {
            if (temp->next->data == key) {
                Node* del = temp->next;
                temp->next = temp->next->next;
                delete del;
            } else temp = temp->next;
        }
    }

    // 3. Find middle
    void findMiddle() {
        Node* slow = head, *fast = head;
        while (fast && fast->next) {
            slow = slow->next; fast = fast->next->next;
        }
        if (slow) cout << "Middle: " << slow->data << "\n";
    }

    // 4. Reverse list
    void reverse() {
        Node* prev = NULL, *curr = head, *next = NULL;
        while (curr) {
            next = curr->next;
            curr->next = prev;
            prev = curr;
            curr = next;
        }
        head = prev;
    }

    // Additional 1: Intersection of two linked lists
    Node* getIntersection(Node* headA, Node* headB) {
        if (!headA || !headB) return NULL;
        Node* a = headA; Node* b = headB;
        while (a != b) {
            a = (a == NULL) ? headB : a->next;
            b = (b == NULL) ? headA : b->next;
        }
        return a;
    }

    // Additional 2: Reverse in groups of K
    Node* reverseK(Node* head, int k) {
        if (!head) return NULL;
        Node* curr = head, *prev = NULL, *next = NULL;
        int count = 0;
        Node* temp = head;
        int i = 0;
        for (i = 0; i < k && temp; i++) temp = temp->next;
        if (i < k) return head; // less than k nodes remain
        while (curr && count < k) {
            next = curr->next;
            curr->next = prev;
            prev = curr;
            curr = next;
            count++;
        }
        if (next) head->next = reverseK(next, k);
        return prev;
    }

    // Additional 3: Remove loop if exists
    void removeLoop() {
        if (!head) return;
        Node* slow = head, *fast = head;
        while (fast && fast->next) {
            slow = slow->next; fast = fast->next->next;
            if (slow == fast) break;
        }
        if (slow == fast) {
            slow = head;
            while (slow->next != fast->next) {
                slow = slow->next; fast = fast->next;
            }
            fast->next = NULL;
        }
    }

    // Additional 4: Rotate left by k
    void rotate(int k) {
        if (!head || k == 0) return;
        Node* temp = head; int len = 1;
        while (temp->next) { temp = temp->next; len++; }
        k = k % len;
        if (k == 0) return;
        temp->next = head; // circular
        for (int i = 0; i < k; i++) temp = temp->next;
        head = temp->next;
        temp->next = NULL;
    }

    // Additional 5: Add two polynomials
    struct PolyNode {
        int coeff, power;
        PolyNode* next;
        PolyNode(int c, int p) { coeff = c; power = p; next = NULL; }
    };

    PolyNode* addPolynomial(PolyNode* p1, PolyNode* p2) {
        PolyNode* res = NULL, *last = NULL;
        while (p1 && p2) {
            int coeff, power;
            if (p1->power == p2->power) {
                coeff = p1->coeff + p2->coeff;
                power = p1->power;
                p1 = p1->next; p2 = p2->next;
            } else if (p1->power > p2->power) {
                coeff = p1->coeff; power = p1->power; p1 = p1->next;
            } else {
                coeff = p2->coeff; power = p2->power; p2 = p2->next;
            }
            PolyNode* n = new PolyNode(coeff, power);
            if (!res) { res = last = n; }
            else { last->next = n; last = n; }
        }
        while (p1) { last->next = new PolyNode(p1->coeff, p1->power); last = last->next; p1 = p1->next; }
        while (p2) { last->next = new PolyNode(p2->coeff, p2->power); last = last->next; p2 = p2->next; }
        return res;
    }
};

// Main driver
int main() {
    LinkedList ll;
    int choice, val, x;
    cout << "Menu:\n1.InsertBegin 2.InsertEnd 3.InsertBefore 4.InsertAfter\n";
    cout << "5.DeleteBegin 6.DeleteEnd 7.DeleteNode 8.Search 9.Display 10.Exit\n";
    while (true) {
        cout << "Enter choice: "; cin >> choice;
        if (choice == 1) { cout << "Value: "; cin >> val; ll.insertAtBegin(val); }
        else if (choice == 2) { cout << "Value: "; cin >> val; ll.insertAtEnd(val); }
        else if (choice == 3) { cout << "Before which val: "; cin >> x; cout << "Value: "; cin >> val; ll.insertBefore(x, val); }
        else if (choice == 4) { cout << "After which val: "; cin >> x; cout << "Value: "; cin >> val; ll.insertAfter(x, val); }
        else if (choice == 5) ll.deleteBegin();
        else if (choice == 6) ll.deleteEnd();
        else if (choice == 7) { cout << "Value to delete: "; cin >> val; ll.deleteNode(val); }
        else if (choice == 8) { cout << "Search value: "; cin >> val; ll.search(val); }
        else if (choice == 9) ll.display();
        else if (choice == 10) break;
    }
}
