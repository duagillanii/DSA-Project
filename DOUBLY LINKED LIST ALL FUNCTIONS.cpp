#include<iostream>
using namespace std;
class node 
{
	int data;
	node * next;
	node * prev ;
	node *temp = head;
    node *last = NULL;
    // Traverse to the last node
    while (temp != NULL) {
        last = temp; // Update 'last' to the current node
        temp = temp->next; // Move to the next node
    }
	
	
	//insert the node at start 
	void insert_node_at_start (int value , node *& head )
	{
		node * startnode = new node ();
		startnode-> data = value;
		startnode -> next = head;
		startnode-> prev = NULL;
		if (head!=NULL)
		{
			head->prev = startnode;
		}
		startnode = head;
	
	}
	
	
	
	//insert at end 
	void insert_at_end(int value, node *&head) {
    node *endnode = new node(); // Create a new node
    endnode->data = value;
    endnode->next = NULL; // It's the last node, so next is NULL
    endnode->prev = NULL;
    // If the list is empty, make the new node the head
    if (head == NULL) {
        head = endnode;
        return;
    }
    // Traverse to the last node
    node *temp = head;
    while (temp->next != NULL) {
        temp = temp->next;
    }
    // Update pointers to insert the new node at the end
    temp->next = endnode;
    endnode->prev = temp;
}


//insert anywhere UNordered 
void insert_anywhere(int value, node *&head) {
    node *anynode = new node(); // Create the new node
    anynode->data = value;
    anynode->next = NULL;
    anynode->prev = NULL;

    cout << "Dear user, enter the position where you want to insert the node:" << endl;
    int position;
    cin >> position;
    // If inserting at the beginning (position 1)
    if (position == 1) {
        anynode->next = head;
        if (head != NULL) {
            head->prev = anynode;
        }
        head = anynode;
        return;
    }
    // Traverse to the node before the desired position
    node *temp = head;
    for (int i = 1; i < position - 1 && temp != NULL; ++i) {
        temp = temp->next;
    }
    // If the position is invalid (out of bounds)
    if (temp == NULL) {
        cout << "Invalid position!" << endl;
        delete anynode; // Free allocated memory
        return;
    }
    // Insert the node at the desired position
    anynode->next = temp->next;
    if (temp->next != NULL) {
        temp->next->prev = anynode;
    }
    temp->next = anynode;
    anynode->prev = temp;
}



//insert anywhere in Ordered 	
void insert_anywhere_ordered(int value, node *&head) {
    node *sorted = new node();
    sorted->data = value;
    sorted->next = NULL;
    sorted->prev = NULL;

    // If the list is empty or the value is smaller than the head's data
    if (head == NULL || head->data >= value) {
        sorted->next = head;
        if (head != NULL) {
            head->prev = sorted;
        }
        head = sorted;
        return;
    }

    // Traverse the list to find the correct position
    node *temp = head;
    while (temp->next != NULL && temp->next->data < value) {
        temp = temp->next;
    }

    // Insert the node
    sorted->next = temp->next;
    if (temp->next != NULL) {
        temp->next->prev = sorted;
    }
    temp->next = sorted;
    sorted->prev = temp;
}

	
}

//delete the node from start 
void delete_from_start (node*&head )
{
	node * temp = head ;
	head = head->next;
	delete temp;
}


// delete the node from the end 
void delete_node_from_end (node *& head)
{
	node * temp= head;
	while (temp->next!=NULL &&temp->next->next!= NULL )
	{
		temp = temp->next;
	}
	node *deletenode;
	deletenode= temp->next;
	delete deletenode;
	temp->next = NULL;
	
}

//dlete from specifiv 
void delete_specific(node *&head) {
    cout << "Please enter the position you want to delete from: ";
    int p1;
    cin >> p1;

    if (head == NULL) {
        cout << "The list is empty!" << endl;
        return;
    }

    // Special case: deleting the head node
    if (p1 == 1) {
        node *del = head;
        head = head->next;
        if (head != NULL) {
            head->prev = NULL;
        }
        delete del;
        return;
    }

    // Traverse to the node before the desired position
    node *temp = head;
    for (int i = 1; i < p1 - 1 && temp->next != NULL; ++i) {
        temp = temp->next;
    }

    // Check if position is valid
    if (temp->next == NULL) {
        cout << "Invalid position!" << endl;
        return;
    }

    // Delete the node at the desired position
    node *del = temp->next;
    temp->next = del->next;
    if (del->next != NULL) {
        del->next->prev = temp;
    }
    delete del;
}


	// display the list 
	void display_list (node * & head )
	{
		node * temp;
		temp = head ;
		while (temp ! = NULL)
		{
			cout << temp->data << " " ;
			temp= temp-> next;
		}
	}
	
	

	
	//display in reverse 
	void display_reverse(node *&head) {
    node *temp = head;
    node *last = NULL;
    // Traverse to the last node
    while (temp != NULL) {
        last = temp; // Update 'last' to the current node
        temp = temp->next; // Move to the next node
    }
    // Traverse backwards from the last node
    while (last != NULL) {
        cout << last->value << " "; // Print the value
        last = last->prev; // Move to the previous node
    }
}

  

}
