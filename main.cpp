#include <iostream>
#include <fstream>
#include <string>
#include <stdexcept>
#include <iomanip>
using namespace std;

const int MAX_HISTORY = 100;
const int MAX_ROOMS = 10;


enum RoomStatus { Ready, Occupied, Booked, Unavailable };

struct RoomNode {
    int id;
    string type;
    RoomStatus status;
    RoomNode* next;

    RoomNode(int roomId, const string& roomType, RoomStatus roomStatus)
        : id(roomId), type(roomType), status(roomStatus), next(nullptr) {}
};

struct FloorNode {
    int floorNumber;
    RoomNode* roomHead;
    FloorNode* left;
    FloorNode* right;

    FloorNode(int floorNum)
        : floorNumber(floorNum), roomHead(nullptr), left(nullptr), right(nullptr) {}
};

template <typename T>
class MyStack {
private:
    struct Node {
        T data;
        Node* next;
        Node(const T& value) : data(value), next(nullptr) {}
    };

    Node* topPtr;

public:
    MyStack() : topPtr(nullptr) {}

    void push(const T& value) {
        Node* newNode = new Node(value);
        newNode->next = topPtr;
        topPtr = newNode;
    }

    T pop() {
        if (topPtr == nullptr) {
            throw runtime_error("Stack is empty!");
        }
        Node* temp = topPtr;
        T value = topPtr->data;
        topPtr = topPtr->next;
        delete temp;
        return value;
    }

    bool empty() const { return topPtr == nullptr; }

    T top() const {
        if (topPtr == nullptr) {
            throw runtime_error("Stack is empty!");
        }
        return topPtr->data;
    }

    ~MyStack() {
        while (!empty()) {
            pop();
        }
    }
};


template <typename T>
class MyQueue {
private:
    struct Node {
        T data;
        Node* next;
        Node(const T& value) : data(value), next(nullptr) {}
    };

    Node* frontPtr;
    Node* rearPtr;

public:
    MyQueue() : frontPtr(nullptr), rearPtr(nullptr) {}

    void push(const T& value) {
        Node* newNode = new Node(value);
        if (rearPtr) {
            rearPtr->next = newNode;
        } else {
            frontPtr = newNode;
        }
        rearPtr = newNode;
    }

    T pop() {
        if (frontPtr == nullptr) {
            throw runtime_error("Queue is empty!");
        }
        Node* temp = frontPtr;
        T value = frontPtr->data;
        frontPtr = frontPtr->next;
        if (frontPtr == nullptr) {
            rearPtr = nullptr;
        }
        delete temp;
        return value;
    }

    bool empty() const { return frontPtr == nullptr; }

    T front() const {
        if (frontPtr == nullptr) {
            throw runtime_error("Queue is empty!");
        }
        return frontPtr->data;
    }

    ~MyQueue() {
        while (!empty()) {
            pop();
        }
    }
};


template <typename T>
class PriorityQueue {
private:
    struct Node {
        T data;
        int priority;
        Node* next;
        Node(const T& value, int p) : data(value), priority(p), next(nullptr) {}
    };

    Node* head;

public:
    PriorityQueue() : head(nullptr) {}

    void push(const T& value, int priority) {
        Node* newNode = new Node(value, priority);
        if (!head || priority > head->priority) {
            newNode->next = head;
            head = newNode;
        } else {
            Node* temp = head;
            while (temp->next && temp->next->priority >= priority) {
                temp = temp->next;
            }
            newNode->next = temp->next;
            temp->next = newNode;
        }
    }

    T pop() {
        if (!head) {
            throw runtime_error("Priority queue is empty!");
        }
        Node* temp = head;
        T value = head->data;
        head = head->next;
        delete temp;
        return value;
    }

    bool empty() const { return head == nullptr; }

    T top() const {
        if (!head) {
            throw runtime_error("Priority queue is empty!");
        }
        return head->data;
    }

    ~PriorityQueue() {
        while (!empty()) {
            pop();
        }
    }
};


class Hotel {
private:
    FloorNode* root;
    MyStack<string> bookingHistory;
    MyQueue<string> bookingQueue;
    PriorityQueue<string> vipQueue;
    int bookingCount = 0;

public:
    Hotel() : root(nullptr) {
        loadBookingHistory();
        initializeRooms();
    }

    void loadBookingHistory() {
        ifstream file("booking_history.txt");
        if (!file.is_open()) {
            cerr << "Warning: Could not open booking_history.txt. Starting with an empty history.\n";
            return;
        }

        string history;
        while (getline(file, history) && bookingCount < MAX_HISTORY) {
            bookingHistory.push(history);
            bookingCount++;
        }
    }

    void saveBookingHistory() {
        ofstream file("booking_history.txt");
        if (!file.is_open()) {
            cerr << "Error: Could not save booking history to booking_history.txt!\n";
            return;
        }

        MyStack<string> tempStack = bookingHistory;
        while (!tempStack.empty()) {
            file << tempStack.pop() << endl;
        }
    }


    void initializeRooms() {
        for (int i = 0; i <= 5; ++i) {
            addFloor(i);
        }
    }

    void addFloor(int floorNum) {
        root = insertFloor(root, floorNum);
        for (int j = 1; j <= MAX_ROOMS; ++j) {
            string roomType = determineRoomType(floorNum);
            addRoomToFloor(root, floorNum * 10 + j, roomType, Ready);
        }
    }

    FloorNode* insertFloor(FloorNode* node, int floorNum) {
        if (node == nullptr) {
            return new FloorNode(floorNum);
        }
        if (floorNum < node->floorNumber) {
            node->left = insertFloor(node->left, floorNum);
        } else {
            node->right = insertFloor(node->right, floorNum);
        }
        return node;
    }

    void addRoomToFloor(FloorNode* node, int roomId, const string& roomType, RoomStatus roomStatus) {
        if (node == nullptr) return;

        if (node->floorNumber == roomId / 10) {
            RoomNode* newRoom = new RoomNode(roomId, roomType, roomStatus);
            if (!node->roomHead) {
                node->roomHead = newRoom;
            } else {
                RoomNode* temp = node->roomHead;
                while (temp->next) {
                    temp = temp->next;
                }
                temp->next = newRoom;
            }
        } else {
            addRoomToFloor(node->left, roomId, roomType, roomStatus);
            addRoomToFloor(node->right, roomId, roomType, roomStatus);
        }
    }

    string determineRoomType(int floorNum) {
        switch (floorNum) {
        case 0: return "Economy";
        case 1: return "Comfort";
        case 2: return "Deluxe";
        case 3: return "Luxury";
        case 4: return "Presidential";
        case 5: return "VIP";
        default: return "Standard";
        }
    }

    void bookRoom() {
        cout << "Booking Options:\n";
        cout << "1. Standard Booking\n";
        cout << "2. VIP Booking\n";
        cout << "Enter your choice: ";
        int choice;
        cin >> choice;

        if (choice == 1) {
            string customerName;
            int floor, room;
            cout << "Enter your name: ";
            cin.ignore();
            getline(cin, customerName);
            cout << "Enter floor number (0-5): ";
            cin >> floor;
            if (floor < 0 || floor > 5) {
                cout << "Invalid floor number! Please try again.\n";
                return;
            }
            cout << "Enter room number (1-10): ";
            cin >> room;
            if (room < 1 || room > 10) {
                cout << "Invalid room number! Please try again.\n";
                return;
            }

            if (bookRoomOnFloor(root, floor, room, customerName)) {
                bookingQueue.push(customerName);
                string historyEntry = customerName + " booked room " + to_string(room) + " on floor " + to_string(floor);
                bookingHistory.push(historyEntry);
                bookingCount++;
                if (bookingCount > MAX_HISTORY) {
                    bookingHistory.pop(); 
                }
                cout << "Room booked successfully!\n";
            } else {
                cout << "Room is not available or already booked.\n";
            }
        } else if (choice == 2) {
            string vipName;
            cout << "Enter your name for VIP booking: ";
            cin.ignore();
            getline(cin, vipName);
            vipQueue.push(vipName, 1); 
            cout << "You have been added to the VIP booking queue. Please wait for confirmation.\n";
        } else {
            cout << "Invalid choice! Please try again.\n";
        }
    }

    bool bookRoomOnFloor(FloorNode* node, int floor, int room, const string& customerName) {
        if (!node) return false;

        if (node->floorNumber == floor) {
            RoomNode* temp = node->roomHead;
            while (temp) {
                if (temp->id == room && temp->status == Ready) {
                    temp->status = Occupied;
                    return true;
                }
                temp = temp->next;
            }
            return false;
        }

        if (floor < node->floorNumber) {
            return bookRoomOnFloor(node->left, floor, room, customerName);
        }
        return bookRoomOnFloor(node->right, floor, room, customerName);
    }

    void checkRoomStatus() {
        cout << "Enter floor number (0-5): ";
        int floor;
        cin >> floor;
        if (floor < 0 || floor > 5) {
            cout << "Invalid floor number! Please try again.\n";
            return;
        }

        cout << "Enter room number (1-10): ";
        int room;
        cin >> room;
        if (room < 1 || room > 10) {
            cout << "Invalid room number! Please try again.\n";
            return;
        }

        RoomStatus status = getRoomStatus(root, floor, room);
        switch (status) {
        case Ready: cout << "Room is available for booking.\n"; break;
        case Occupied: cout << "Room is currently occupied.\n"; break;
        case Booked: cout << "Room is booked.\n"; break;
        case Unavailable: cout << "Room is unavailable.\n"; break;
        default: cout << "Room not found.\n"; break;
        }
    }

    RoomStatus getRoomStatus(FloorNode* node, int floor, int room) {
        if (!node) return Unavailable;

        if (node->floorNumber == floor) {
            RoomNode* temp = node->roomHead;
            while (temp) {
                if (temp->id == room) {
                    return temp->status;
                }
                temp = temp->next;
            }
            return Unavailable;
        }

        if (floor < node->floorNumber) {
            return getRoomStatus(node->left, floor, room);
        }
        return getRoomStatus(node->right, floor, room);
    }

    void viewAvailableRooms() {
        cout << "\nAvailable Rooms:\n";
        cout << left << setw(10) << "Floor"
            << setw(10) << "Room ID"
            << setw(15) << "Room Type"
            << setw(10) << "Status" << endl;
        cout << string(45, '-') << endl; 

        bool anyAvailable = false;
        
        viewAvailableRoomsOnFloor(root, anyAvailable);
        if (!anyAvailable) {
            cout << "No rooms are available at the moment.\n";
        }
    }

    void viewAvailableRoomsOnFloor(FloorNode* node, bool& anyAvailable) {
        if (node == nullptr) return;

        
        RoomNode* room = node->roomHead;
        while (room) {
            if (room->status == Ready) {
                cout << left << std::setw(10) << node->floorNumber
                    << setw(10) << room->id
                    << setw(15) << room->type
                    << setw(10) << "Available" << endl;
                anyAvailable = true;
            }
            room = room->next;
        }

       
        viewAvailableRoomsOnFloor(node->left, anyAvailable);
        viewAvailableRoomsOnFloor(node->right, anyAvailable);
    }

    void checkoutRoom(int roomID) {
        cout << "\nProcessing checkout for Room ID: " << roomID << endl;

        if (checkoutRoomOnFloor(root, roomID)) {
            cout << "Room ID " << roomID << " has been successfully checked out.\n";
            cout << "The room is now available for new bookings.\n";
        } else {
            cout << "Room ID " << roomID << " not found or is already available.\n";
        }
    }

    
    bool checkoutRoomOnFloor(FloorNode* node, int roomID) {
        if (node == nullptr) return false;

       
        RoomNode* room = node->roomHead;
        while (room) {
            if (room->id == roomID) {
                if (room->status == Occupied) {
                    room->status = Ready; 
                    return true;          
                } else {
                    return false;         
                }
            }
            room = room->next;
        }

        
        return checkoutRoomOnFloor(node->left, roomID) || checkoutRoomOnFloor(node->right, roomID);
    }

    void viewBookingHistory() {
        cout << "\nBooking History (most recent first):\n";
        MyStack<string> tempStack = bookingHistory;
        int count = 1;
        while (!tempStack.empty()) {
            cout << count << ". " << tempStack.pop() << endl;
            count++;
        }
        if (count == 1) {
            cout << "No bookings found.\n";
        }
    }

    void processVIPBookings() {
        cout << "\nProcessing VIP bookings:\n";
        while (!vipQueue.empty()) {
            string vipName = vipQueue.pop();
            cout << vipName << " is now being booked for a VIP room.\n";
            
        }
    }

    void displayMainMenu() {
        cout << "\nWelcome to Hotel Management System\n";
        cout << "1. Book a Room\n";
        cout << "2. Checkout Room\n";
        cout << "3. Check Room Status\n";
        cout << "4. View All Available Rooms\n";
        cout << "5. Process VIP Bookings\n";
        cout << "6. View Booking History\n"; 
        cout << "7. Exit\n";
    }


    void run() {
    int choice;
    do {
        displayMainMenu();
        cout << "\nEnter your choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            bookRoom();
            break;
        case 2:
            int roomIDToCheckout;
            cout << "\nEnter Room ID to checkout: ";
            cin >> roomIDToCheckout;
            checkoutRoom(roomIDToCheckout);
            break;
        case 3:
            checkRoomStatus();
            break;
        case 4:
            viewAvailableRooms();
            break;
        case 5:
            processVIPBookings();
            break;
        case 6:
            viewBookingHistory();
            break;
        case 7:
            saveBookingHistory();
            cout << "Exiting the system. Goodbye!\n";
            break;
        default:
            cout << "Invalid choice! Please try again.\n";
        }
    } while (choice != 6);
}

};

int main() {
    Hotel hotel;
    hotel.run();
    return 0;
}
