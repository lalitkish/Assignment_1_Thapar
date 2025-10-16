#include <iostream>
using namespace std;
class Advanced_List_Problems {
private:
    struct CLLNode {
        int data;
        CLLNode* next;
    };

    CLLNode* create_cll_node(int data) {
        CLLNode* new_node = new CLLNode;
        new_node->data = data;
        new_node->next = nullptr;
        return new_node;
    }
    
    void display_cll(CLLNode* head) {
        if (head == nullptr) {
            cout << "Empty";
            return;
        }
        CLLNode* current = head;
        do {
            cout << current->data;
            if (current->next != head) {
                cout << "->";
            }
            current = current->next;
        } while (current != head);
    }

public:
    Advanced_List_Problems() {}

    void split_circular_list() { // Additional Q1
        cout << "\n========================================\n";
        cout << " Advanced Problem: Split Circular List (Add. Q1)\n";
        
        CLLNode* head = create_cll_node(10);
        CLLNode* n2 = create_cll_node(4);
        CLLNode* n3 = create_cll_node(9);
        head->next = n2;
        n2->next = n3;
        n3->next = head; 

        CLLNode* head1 = nullptr;
        CLLNode* head2 = nullptr;

        if (head == nullptr) {
            cout << "List is empty.\n";
            return;
        }

        CLLNode* slow = head;
        CLLNode* fast = head->next;

        while (fast != head && fast->next != head) {
            fast = fast->next->next;
            slow = slow->next;
        }

        if (fast->next == head) { 
            slow = slow->next;
        }

        head1 = head;
        head2 = slow->next;

        slow->next = head1; 
        
        CLLNode* last_of_second = head2;
        while (last_of_second->next != head) {
            last_of_second = last_of_second->next;
        }
        last_of_second->next = head2;
        
        cout << "Input: 10->4->9\n";
        cout << "Output: ";
        
        display_cll(head1);
        cout << ",";
        display_cll(head2);
        cout << "\n";
        
        // Cleanup logic removed for brevity
    }

    void remove_even_parity_nodes() { // Additional Q2
        cout << "\n--- Additional Q2: Remove Even Parity Nodes ---\n";
        cout << "Parity means no of 1 in binary form.\n";
        cout << "The task is to remove all the nodes from each list which contains elements whose parity is even.\n";
        cout << "Example Input CLL: $9\\rightarrow11\\rightarrow34\\rightarrow>6\\rightarrow13\\rightarrow>21$\n";
        cout << "Expected Output: $11\\rightarrow13\\rightarrow>21$\n";
    }

    void reverse_group_k_dll() { // Additional Q3
        cout << "\n--- Additional Q3: Reverse Groups of K in DLL ---\n";
        cout << "The task is to reverse every group of k nodes in the list.\n";
        cout << "If the number of nodes is not a multiple of k then left-out nodes, in the end should be considered as a group and must be reversed.\n";
        cout << "Example Input: $1<.>2<.>3\\hookrightarrow4<.>$ NULL, $k=2$\n";
        cout << "Expected Output: $2<.>1<.>4<-3<.>$ <-> NULL.\n";
    }

    void correct_random_pointer() { // Additional Q4
        cout << "\n--- Additional Q4: Correct Random Pointer in DLL ---\n";
        cout << "Given a doubly linked list having exactly one of the node pointing to a random node in the list, the task is to correct this random pointer.\n";
    }

    void convert_2d_matrix_to_dll() { // Additional Q5
        cout << "\n--- Additional Q5: Convert 2D Matrix to Multi-Pointer DLL ---\n";
        cout << "The task is to convert a 2D matrix into a doubly-linked list with four pointers that are next, previous, up, and down.\n";
        cout << "Example Input: 2D matrix 123, 456, 789\n";
    }
};

int main() {

    
    cout << "Running Advanced List Problems (Additional Q1-Q5):\n";
    Advanced_List_Problems advanced_manager;
    advanced_manager.split_circular_list();
    advanced_manager.remove_even_parity_nodes();
    advanced_manager.reverse_group_k_dll();
    advanced_manager.correct_random_pointer();
    advanced_manager.convert_2d_matrix_to_dll();

    return 0;
}