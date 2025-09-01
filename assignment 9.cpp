// Author: Aidan Woodcock
// Assignment: Assignment 9
// Date: 7/20/25
// Description: uses a singly linked list to store a list of positive whole numbers. It allows
// the user to add, remove, search, and display names. It keeps the list ordered from smallest to largest at all times.

#include <iostream>
#include <fstream>
#include <cstring>

using namespace std;

struct entry {
    int number;
    entry * next; // self referential pointer to the next entry in the list
};

// prototypes
char displayMenu();
int getValue();
void displayList(entry *head);
bool checkForDuplicates(entry *head, int value);
void addNode(entry* &head);
void deleteNode(entry* &head);
void search(entry*);

int main(){
    entry *head = nullptr; // head pointer to the linked list
    char choice;

    do {
        choice = displayMenu(); // display the menu and get user choice
        switch (choice) {
            case '1':
                addNode(head); // add a new node to the list
                break;
            case '2':
                deleteNode(head); // delete a node from the list
                break;
            case '3':
                search(head); // search for a node in the list
                break;
            case '4':
                displayList(head); // display the contents of the list
                break;
            case '5':
                cout << "Exiting program." << endl; // exit the program
                break;
            default: 
                if(choice != '5') {
                cout << "Invalid choice. Please try again." << endl; // handle invalid input
                }
        }
    }   
    while (choice != '5'); // loop until the user chooses to exit

    cout << "Thank you for using the program!" << endl; 

    return 0;
}
// displays the menu with 5 options and returns the user's choice
char displayMenu() {
    char choice;
    cout << "Menu:" << endl;
    cout << "1. Add a number" << endl;
    cout << "2. Remove a number" << endl;
    cout << "3. Search for a number" << endl;
    cout << "4. Display all numbers" << endl;
    cout << "5. Exit" << endl;
    cout << "Enter your choice: ";
    cin >> choice;

    choice = toupper(choice);

    return choice; 
}
// checks for duplicates in the list before adding a new node
bool checkForDuplicates(entry *head, int value) {
    entry *current = head; 
    bool isDupe = false; 

    while (current != NULL) { 
        if (current->number == value) { 
            isDupe = true; 
            return true; 
        }
        current = current->next; 
    }
    return isDupe;
}
// adds a new node to the list in sorted order. Checks duplicates and checks if value is a positive whole number
void addNode(entry* &head) {
    int value;
    entry *curr;
    entry *prev = NULL;
    entry *newNode;

    cout << "Enter a positive whole number to add: ";
    cin >> value;

    if (value <= 0 ) { // check if the value is a positive whole number
        cout << "please enter a positive whole number." << endl;
        return;
    }
    if(checkForDuplicates(head, value)) {
        cout << "Number already exists in the list." << endl; // check for duplicates
        return;
    }  
    newNode = new entry;   
    newNode->number = value;
    newNode->next = NULL;

    if (head == nullptr || value < head->number) { // insert at the beginning if list is empty or value is smallest
        newNode->next = head;
        head = newNode;
    } else { 
        curr = head;
        while (curr->next != NULL && curr->next->number < value) { 
            curr = curr->next;
        }
        newNode->next = curr->next;
        curr->next = newNode;
    }
}
void deleteNode(entry* &head) {
    int value;
    entry *curr;
    entry *prev;    

    if (head == nullptr) { // check if the list is empty
        cout << "List is empty. Nothing to delete." << endl;
        return;
    }
    else{
        //get value to delete
        cout << "Enter a positive whole number to delete: ";
        cin >> value;
        curr = head; 
        prev = NULL;
        //traverse the list to find the node to delete
        while(curr != NULL && curr->number != value) {
            prev = curr; // keep track of the previous node
            curr = curr->next; // move to the next node
        }
        if(curr == NULL) { // if the node was not found
            cout << "Number not found in the list." << endl; 
            return; 
        }
        else {
            if (prev == NULL) { // if the node to delete is the head move the head pointer to the next node, else link the previous to the next node
                head = head->next; 
            } 
            else { 
                prev->next = curr->next;    
            }
            delete curr; 
        }
    }
}
// displays the contents of the list
void displayList(entry *head) {
    entry *curr = head; 
    
    if (head == nullptr) { 
        cout << "List is empty." << endl;
        return;
    }
    // displays each number then moves to the next node until the end of the list
    while (curr != NULL) {
        cout << curr->number << " "; 
        curr = curr->next; 
    }
    cout << endl; 
}
// searches for a number in the list and displays if it was found or not
void search(entry *head) {
    int value;
    entry *curr = head; 
    bool found = false; 

    cout << "Enter a positive whole number to search for: ";
    cin >> value;

    while (curr != NULL) { 
        if (curr->number == value) {
            found = true;
            break;
        }
        curr = curr->next; // move to the next node
    }
  
    if (found) {
        cout << "Number " << value << " found in the list." << endl; // display success message
    } else {
        cout << "Number " << value << " not found in the list." << endl; // display failure message
    }
}