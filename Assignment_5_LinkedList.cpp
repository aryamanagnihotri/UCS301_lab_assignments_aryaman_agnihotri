#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* next;
};

Node* head = NULL;

// (a) Insertion at the beginning
void insertAtBeginning(int value) {
    Node* newNode = new Node{value, head};
    head = newNode;
}

// (b) Insertion at the end
void insertAtEnd(int value) {
    Node* newNode = new Node{value, NULL};
    if (head == NULL) {
        head = newNode;
        return;
    }
    Node* temp = head;
    while (temp->next != NULL) temp = temp->next;
    temp->next = newNode;
}

// (c) Insertion before/after a node
void insertBeforeAfter(int value, int key, bool after) {
    Node* newNode = new Node{value, NULL};
    Node* temp = head;
    if (temp == NULL) return;

    if (!after) { 
        if (head->data == key) {
            newNode->next = head;
            head = newNode;
            return;
        }
        while (temp->next && temp->next->data != key) temp = temp->next;
        if (temp->next) {
            newNode->next = temp->next;
            temp->next = newNode;
        }
    } else { 
        while (temp && temp->data != key) temp = temp->next;
        if (temp) {
            newNode->next = temp->next;
            temp->next = newNode;
        }
    }
}

// (d) Deletion from beginning
void deleteFromBeginning() {
    if (head == NULL) return;
    Node* temp = head;
    head = head->next;
    delete temp;
}

// (e) Deletion from end
void deleteFromEnd() {
    if (head == NULL) return;
    if (head->next == NULL) {
        delete head;
        head = NULL;
        return;
    }
    Node* temp = head;
    while (temp->next->next != NULL) temp = temp->next;
    delete temp->next;
    temp->next = NULL;
}

// (f) Deletion of specific node
void deleteValue(int key) {
    if (head == NULL) return;
    if (head->data == key) {
        Node* temp = head;
        head = head->next;
        delete temp;
        return;
    }
    Node* temp = head;
    while (temp->next && temp->next->data != key) temp = temp->next;
    if (temp->next) {
        Node* toDelete = temp->next;
        temp->next = toDelete->next;
        delete toDelete;
    }
}

// (g) Search and display position
void search(int key) {
    Node* temp = head;
    int pos = 1;
    while (temp) {
        if (temp->data == key) {
            cout << "Element found at position: " << pos << endl;
            return;
        }
        temp = temp->next;
        pos++;
    }
    cout << "Element not found\n";
}

// (h) Display list
void display() {
    Node* temp = head;
    cout << "List: ";
    while (temp) {
        cout << temp->data << " -> ";
        temp = temp->next;
    }
    cout << "NULL\n";
}
//Q2 Write a program to count the number of occurrences of a given key in a singly linked
//ist and then delete all the occurrences.
int countAndDelete(Node*& head, int key) {
    int count = 0;
    while (head && head->data == key) {
        Node* temp = head;
        head = head->next;
        delete temp;
        count++;
    }
    Node* curr = head;
    while (curr && curr->next) {
        if (curr->next->data == key) {
            Node* temp = curr->next;
            curr->next = temp->next;
            delete temp;
            count++;
        } else {
            curr = curr->next;
        }
    }
    return count;
}
//Q3 Write a program to find the middle of a linked list.
int findMiddle(Node* head) {
    Node *slow = head, *fast = head;
    while (fast && fast->next) {
        slow = slow->next;
        fast = fast->next->next;
    }
    return slow->data;
}
//Q4 Write a program to reverse a linked list.
Node* reverseList(Node* head) {
    Node *prev = NULL, *curr = head, *next = NULL;
    while (curr) {
        next = curr->next;
        curr->next = prev;
        prev = curr;
        curr = next;
    }
    return prev;
}

