#include <iostream>
using namespace std;

class Stack {
private:
    int *arr; // Dynamic array for the stack
    int top;  // Index of the top element
    int capacity; // Maximum size of the stack

public:
    // Constructor to initialize the stack with a given size
    Stack(int N) {
        arr = new int[N];
        capacity = N;
        top = -1;
    }

    // Destructor to free allocated memory
    ~Stack() {
        delete[] arr;
    }

    // Push function to add an element to the stack
    void push(int x) {
        if (top == capacity - 1) {
            cout << "Stack overflow, cannot add anything" << endl;
            return;
        } else {
            top++;
            arr[top] = x;
        }
    }

    // Pop function to remove the top element from the stack
    void pop() {
        if (top == -1) {
            cout << "Stack is empty, nothing to delete" << endl;
        } else {
            top--;
        }
    }

    // Top function to get the top element of the stack
    void peek() {
        if (top == -1) {
            cout << "The stack is empty" << endl;
        } else {
            cout << "Top element: " << arr[top] << endl;
        }
    }

    // Empty function to check if the stack is empty
    void isEmpty() {
        if (top == -1) {
            cout << "Stack is empty" << endl;
        } else {
            cout << "Stack is not empty" << endl;
        }
    }
};

int main() {
    // Create a stack with a capacity of 5
    Stack stack(5);

    stack.push(10);
    stack.push(20);
    stack.push(30);

    stack.peek(); // Output: Top element: 30

    stack.isEmpty(); // Output: Stack is not empty

    stack.pop();
    stack.peek(); // Output: Top element: 20

    stack.pop();
    stack.pop();
    stack.pop(); // Output: Stack is empty, nothing to delete

    stack.isEmpty(); // Output: Stack is empty

    return 0;
}

