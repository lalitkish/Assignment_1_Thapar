#include <iostream>
#include <stack>
#include <cmath>

using namespace std;

struct DLLNode {
    int data;
    char char_data; 
    DLLNode* prev;
    DLLNode* next;
};

struct CLLNode {
    int data;
    CLLNode* next;
};

class Foundational_List_Ops {
private:
    DLLNode* dll_head;
    CLLNode* cll_head;

    DLLNode* create_dll_node(int data, char c_data = '\0') {
        DLLNode* new_node = new DLLNode;
        new_node->data = data;
        new_node->char_data = c_data;
        new_node->prev = nullptr;
        new_node->next = nullptr;
        return new_node;
    }

    CLLNode* create_cll_node(int data) {
        CLLNode* new_node = new CLLNode;
        new_node->data = data;
        new_node->next = nullptr;
        return new_node;
    }

public:
    Foundational_List_Ops() : dll_head(nullptr), cll_head(nullptr) {}

    
    
    // DLL OPERATIONS (Q1, Q3, Q4)

    void dll_insert_first(int data) { // Q1(a)
        DLLNode* new_node = create_dll_node(data);
        if (dll_head == nullptr) {
            dll_head = new_node;
        } else {
            new_node->next = dll_head;
            dll_head->prev = new_node;
            dll_head = new_node;
        }
    }
    
    void dll_delete_node(int target_data) { // Q1(b)
        DLLNode* current = dll_head;
        while (current != nullptr && current->data != target_data) {
            current = current->next;
        }
        if (current == nullptr) {
            cout << "Node " << target_data << " not found in DLL.\n";
            return;
        }
        if (current == dll_head) {
            dll_head = current->next;
            if (dll_head != nullptr) dll_head->prev = nullptr;
        }
        else {
            current->prev->next = current->next;
            if (current->next != nullptr) {
                current->next->prev = current->prev;
            }
        }
        delete current;
        cout << "Deleted node with data " << target_data << " from DLL.\n";
    }

    void dll_display() {
        if (dll_head == nullptr) {
            cout << "Doubly Linked List is Empty.\n";
            return;
        }
        cout << "DLL: Head -> ";
        DLLNode* current = dll_head;
        while (current != nullptr) {
            cout << current->data << " <-> ";
            current = current->next;
        }
        cout << "NULL\n";
    }

    int dll_size() { // Q3(i)
        int count = 0;
        DLLNode* current = dll_head;
        while (current != nullptr) {
            count++;
            current = current->next;
        }
        return count;
    }

    bool dll_check_palindrome() { // Q4
        cout << "\n--- Palindrome Check (Q4) ---\n";
        
        DLLNode* L1 = create_dll_node(0, 'L');
        DLLNode* E1 = create_dll_node(0, 'E');
        DLLNode* V = create_dll_node(0, 'V');
        DLLNode* E2 = create_dll_node(0, 'E');
        DLLNode* L2 = create_dll_node(0, 'L');
        
        L1->next = E1; E1->prev = L1;
        E1->next = V; V->prev = E1;
        V->next = E2; E2->prev = V;
        E2->next = L2; L2->prev = E2;
        L2->next = nullptr;
        dll_head = L1;

        DLLNode* left = dll_head;
        if (left == nullptr) return true;

        DLLNode* right = L2;

        while (left != right && left->prev != right) {
            if (left->char_data != right->char_data) {
                cout << "Input: L-E-V-E-L\n";
                cout << "Output: False\n";
                return false;
            }
            left = left->next;
            right = right->prev;
        }
        cout << "Input: L-E-V-E-L\n"; 
        cout << "Output: True\n";
        
        // Cleanup
        DLLNode* current = dll_head;
        while(current) {
            DLLNode* temp = current;
            current = current->next;
            delete temp;
        }
        dll_head = nullptr;
        return true;
    }

    // CLL OPERATIONS (Q1, Q2, Q3, Q5)
    
    void cll_insert_last(int data) { // Q1(a) 
        CLLNode* new_node = create_cll_node(data);
        if (cll_head == nullptr) {
            cll_head = new_node;
            new_node->next = cll_head;
        } else {
            CLLNode* current = cll_head;
            while (current->next != cll_head) {
                current = current->next;
            }
            new_node->next = cll_head;
            current->next = new_node;
        }
    }

    void cll_delete_node(int target_data) { // Q1(b)
        if (cll_head == nullptr) return;

        CLLNode* current = cll_head;
        CLLNode* prev = nullptr;

        do {
            if (current->data == target_data) {
                if (current->next == cll_head && current == cll_head) {
                    delete cll_head;
                    cll_head = nullptr;
                    cout << "Deleted the only node " << target_data << " from CLL.\n";
                    return;
                }
                if (current == cll_head) {
                    CLLNode* last = cll_head;
                    while (last->next != cll_head) last = last->next;
                    cll_head = cll_head->next;
                    last->next = cll_head;
                } else {
                    prev->next = current->next;
                }
                delete current;
                cout << "Deleted node with data " << target_data << " from CLL.\n";
                return;
            }
            prev = current;
            current = current->next;
        } while (current != cll_head);

        cout << "Node " << target_data << " not found in CLL.\n";
    }

    void cll_display_with_head_repeat() { // Q2
        cout << "\n--- CLL Display (Q2) ---\n";
        
        cll_head = nullptr;
        cll_insert_last(20);
        cll_insert_last(100);
        cll_insert_last(40);
        cll_insert_last(80);
        cll_insert_last(60);

        if (cll_head == nullptr) {
            cout << "Circular Linked List is Empty.\n";
            return;
        }

        cout << "Input: $20\\rightarrow100\\rightarrow40\\rightarrow80\\rightarrow60.$\n";
        cout << "Output: ";
        CLLNode* current = cll_head;
        do {
            cout << current->data << " ";
            current = current->next;
        } while (current != cll_head);

        cout << cll_head->data << ".\n";
    }

    int cll_size() { // Q3(ii)
        if (cll_head == nullptr) return 0;
        int count = 0;
        CLLNode* current = cll_head;
        do {
            count++;
            current = current->next;
        } while (current != cll_head);
        return count;
    }

    bool is_circular(CLLNode* list_head) { // Q5
        if (list_head == nullptr) return false;

        CLLNode* slow = list_head;
        CLLNode* fast = list_head->next;

        while (fast != nullptr && fast->next != nullptr) {
            if (slow == fast) return true;
            slow = slow->next;
            fast = fast->next->next;
        }
        return false;
    }
    
    void check_is_circular_example() { // Q5
        cout << "\n--- Is Circular Check (Q5) ---\n";
        
        CLLNode* c_h = create_cll_node(2);
        CLLNode* c_n2 = create_cll_node(4);
        CLLNode* c_n3 = create_cll_node(6);
        CLLNode* c_n4 = create_cll_node(7);
        CLLNode* c_n5 = create_cll_node(5);
        
        c_h->next = c_n2;
        c_n2->next = c_n3;
        c_n3->next = c_n4;
        c_n4->next = c_n5;
        c_n5->next = c_h; 

        cout << "Input: LinkedList: 2->4->6->7->5 (Circular)\n";
        cout << "Output: " << (is_circular(c_h) ? "True" : "False") << "\n";
        
        // Cleanup
        c_n4->next = nullptr; 
        delete c_n5; delete c_n4; delete c_n3; delete c_n2; delete c_h;
    }

    void run_foundational_checks() {
        dll_check_palindrome();
        cll_display_with_head_repeat();
        check_is_circular_example();
        cout << "\nSize of CLL (example '20...') is: " << cll_size() << "\n";
    }
};