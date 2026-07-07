#include <iostream>
using namespace std;

class node {
public:
    int data;
    node *next;

    // Insert at start
    void insert_at_start(int value, node *&head) {
        node *startnode = new node();
        startnode->data = value;
        startnode->next = head;
        head = startnode;
    }
    

    // Insert at end
    void insert_at_end(int value, node *&head) {
        node *endnode = new node();
        endnode->data = value;
        endnode->next = NULL;
        if (head == NULL) {
            head = endnode;
        } else {
            temp = head;
            while (temp->next != NULL) {
                temp = temp->next;
            }
            temp->next = endnode;
        }
    }

    // Insert the node anywhere in an unordered linked list
    void insert_anywhere(int value, node *&head) {

        node *insertnode = new node();
        insertnode->data = value;
        insertnode->next = NULL;

        cout << "Enter the position where you want to insert the node: ";
        int position;
        cin >> position;

        if (head == NULL || position == 1) {
            insertnode->next = head;
            head = insertnode;
            return;
        }

        temp = head;
        for (int i = 1; temp != NULL && i < position - 1; ++i) {
            temp = temp->next;
        }

        if (temp == NULL) {
            cout << "Position out of range." << endl;
            delete insertnode;
            return;
        }

        insertnode->next = temp->next;
        temp->next = insertnode;
    }

    // Insert the node in an ordered linked list
    void insert_in_order(int value, node *&head) {

        node *new_node = new node();
        new_node->data = value;
        new_node->next = NULL;

        if (head == NULL || head->data >= value) {
            new_node->next = head;
            head = new_node;
            return;
        }

        temp = head;
        while (temp->next != NULL && temp->next->data < value) {
            temp = temp->next;
        }

        new_node->next = temp->next;
        temp->next = new_node;
    }

    // Delete the node from the start
    void delete_from_start(node *&head) {
        if (head == NULL) {
            cout << "List is empty. There is nothing to delete." << endl;
            return;
        }
        node *temp = head;
        head = head->next;
        delete temp;
    }

    // Delete from the end
    void delete_from_end(node *&head) {
        if (head == NULL) {
            cout << "List is empty. There is nothing to delete." << endl;
            return;
        }
        if (head->next == NULL) {
            delete head;
            head = NULL;
            return;
        }
        node *temp = head;
        while (temp->next != NULL && temp->next->next != NULL) {
            temp = temp->next;
        }
        delete temp->next;
        temp->next = NULL;
    }

    // Delete from a specific position
    void delete_from_specific(node *&head) {
        if (head == NULL) {
            cout << "List is empty. There is nothing to delete." << endl;
            return;
        }

        node *temp = head;
        cout << "Enter the position you want to delete the node from: ";
        int p1;
        cin >> p1;

        if (p1 == 1) {
            node *delete_node = head;
            head = head->next;
            delete delete_node;
            return;
        }

        for (int i = 1; temp != NULL && i < p1 - 1; ++i) {
            temp = temp->next;
        }

        if (temp == NULL || temp->next == NULL) {
            cout << "Position out of range." << endl;
            return;
        }

        node *delete_node = temp->next;
        temp->next = temp->next->next;
        delete delete_node;
    }

    // Print the linked list
    void print_the_list(node *head) {
        if (head == NULL) {
            cout << "The list is empty." << endl;
            return;
        }
        node *temp = head;
        while (temp != NULL) {
            cout << temp->data << " ";
            temp = temp->next;
        }
        cout << endl;
    }
    
    // Destroy the linked list 
    void destroyList(node *&head) {
        node* temp; // Single pointer to traverse and delete nodes
        while (head != NULL ) {
            temp = head;
            head = head->next; // Move head to the next node
            delete temp;   // Delete the current node
        }
        cout << "Linked list destroyed successfully!" << endl;
    }
    
    
        // copy the linked list 
        node copyList() const {
    
        node newList;
        newList.destroyList();

        if (head == NULL) { // If the original list is empty
            return newList;
        }

        Node* temp = head; // Pointer to traverse the original list

        while (temp != NULL) {
            // Insert each node at the tail of the new list
            newList.insert_at_end(temp->data);
            temp = temp->next;
        }
    

    // Remove duplicates
    node* removeDuplicates(node *head) {
        if (head == NULL) return NULL;
        node* temp = head; // Start from the head
        while (temp != NULL && temp->next != NULL) { // Ensure temp and temp->next are valid
            if (temp->data == temp->next->data) {
                node* duplicate = temp->next;    // Node to be removed
                temp->next = temp->next->next;   // Skip the duplicate node
                delete duplicate;                // Free memory
            } else {
                temp = temp->next;               // Move to the next node if no duplicate
            }
        }
        return head; // Return the updated list
    }
   
    // Reverse the linked list 
    node* reverseLinkedList(node *head) {
        node* prev = NULL;  // Initially, prev is null.
        node* temp = head;     // curr points to the head.

        while (temp != NULL) { 
            node* next = temp->next;  // Save the next node.
            temp->next = prev;        // Reverse the current node's link.
            prev = temp;              // Move prev to curr.
            temp = next;              // Move curr to next node.
        }
        return prev;  // prev now points to the new head (reversed list).
    }
};

int main() {
    node n1;
    node *head = NULL;

    // Insert elements
    n1.insert_at_start(40, head);
    n1.insert_at_end(75, head);
    n1.insert_anywhere(44, head);
    n1.insert_anywhere(23, head);
    n1.insert_anywhere(20, head);
    n1.insert_in_order(12, head);

    cout << "Original List: ";
    n1.print_the_list(head);

    // Delete operations
    n1.delete_from_start(head);
    n1.delete_from_specific(head);
    n1.delete_from_end(head);

    cout << "List after deletions: ";
    n1.print_the_list(head);

    // Copy the linked list
    node* copiedList = n1.copyList(head);
    cout << "Copied List: ";
    n1.print_the_list(copiedList);

    // Remove duplicates (for demonstration, adding some duplicates)
    n1.insert_at_end(20, head);
    n1.insert_at_end(20, head);  // Duplicate
}

