//Q1
void insertBegin(int val) {
        Node *n = new Node(val);
        if(!head) {
            head = n;
        } else {
            n->next = head;
            head->prev = n;
            head = n;
        }
    }

// Insert at End
    void insertEnd(int val) {
        Node *n = new Node(val);
        if(!head) {
            head = n;
            return;
        }
        Node *temp = head;
        while(temp->next) temp = temp->next;
        temp->next = n;
        n->prev = temp;
    }

    // Insert After a value
    void insertAfter(int key, int val) {
        Node *temp = head;
        while(temp && temp->data != key) temp = temp->next;
        if(!temp) { cout << "Key not found\n"; return; }

        Node *n = new Node(val);
        n->next = temp->next;
        n->prev = temp;
        if(temp->next) temp->next->prev = n;
        temp->next = n;
    }

    // Insert Before a value
    void insertBefore(int key, int val) {
        if(!head) return;
        if(head->data == key) {
            insertBegin(val);
            return;
        }

        Node *temp = head;
        while(temp && temp->data != key) temp = temp->next;
        if(!temp) { cout << "Key not found\n"; return; }

        Node *n = new Node(val);
        n->next = temp;
        n->prev = temp->prev;
        temp->prev->next = n;
        temp->prev = n;
    }

    // Delete node with specific value
    void deleteNode(int key) {
        if(!head) return;

        Node *temp = head;

        // Delete first node
        if(temp->data == key) {
            head = temp->next;
            if(head) head->prev = NULL;
            delete temp;
            return;
        }

        while(temp && temp->data != key) temp = temp->next;
        if(!temp) { cout << "Node not found\n"; return; }

        if(temp->next) temp->next->prev = temp->prev;
        temp->prev->next = temp->next;

        delete temp;
    }

    // Search
    void search(int key) {
        Node *temp = head;
        int pos = 1;
        while(temp) {
            if(temp->data == key) {
                cout << "Found at position " << pos << "\n";
                return;
            }
            temp = temp->next;
            pos++;
        }
        cout << "Value not found\n";
    }

    // Display
    void display() {
        Node *temp = head;
        if(!temp) { cout << "List empty\n"; return; }
        while(temp) {
            cout << temp->data << " ";
            temp = temp->next;
        }
        cout << endl;
    }
};

// ========================= CIRCULAR LINKED LIST =========================

class CLL {
    struct Node {
        int data;
        Node *next;
        Node(int v) { data = v; next = NULL; }
    };

    Node *head;

public:
    CLL() { head = NULL; }

    // Insert at Beginning
    void insertBegin(int val) {
        Node *n = new Node(val);
        if(!head) {
            head = n;
            n->next = n;
        } else {
            Node *temp = head;
            while(temp->next != head) temp = temp->next;
            n->next = head;
            temp->next = n;
            head = n;
        }
    }

    // Insert at End
    void insertEnd(int val) {
        Node *n = new Node(val);
        if(!head) {
            head = n;
            n->next = n;
            return;
        }
        Node *temp = head;
        while(temp->next != head) temp = temp->next;
        temp->next = n;
        n->next = head;
    }

    // Insert After
    void insertAfter(int key, int val) {
        if(!head) return;

        Node *temp = head;
        do {
            if(temp->data == key) {
                Node *n = new Node(val);
                n->next = temp->next;
                temp->next = n;
                return;
            }
            temp = temp->next;
        } while(temp != head);

        cout << "Key not found\n";
    }

    // Insert Before
    void insertBefore(int key, int val) {
        if(!head) return;

        // If inserting before head
        if(head->data == key) {
            insertBegin(val);
            return;
        }

        Node *temp = head;
        do {
            if(temp->next->data == key) {
                Node *n = new Node(val);
                n->next = temp->next;
                temp->next = n;
                return;
            }
            temp = temp->next;
        } while(temp != head);

        cout << "Key not found\n";
    }

    // Delete a node
    void deleteNode(int key) {
        if(!head) return;

        Node *temp = head;

        // If head node
        if(head->data == key) {
            Node *last = head;
            while(last->next != head) last = last->next;

            if(last == head) { // Single node
                delete head;
                head = NULL;
                return;
            }

            last->next = head->next;
            Node *del = head;
            head = head->next;
            delete del;
            return;
        }

        // Middle or last
        do {
            if(temp->next->data == key) {
                Node *del = temp->next;
                temp->next = del->next;
                delete del;
                return;
            }
            temp = temp->next;
        } while(temp != head);

        cout << "Node not found\n";
    }

    // Search
    void search(int key) {
        if(!head) return;
        int pos = 1;
        Node *temp = head;
        do {
            if(temp->data == key) {
                cout << "Found at position " << pos << "\n";
                return;
            }
            temp = temp->next;
            pos++;
        } while(temp != head);

        cout << "Value not found\n";
    }

    // Display
    void display() {
        if(!head) { cout << "List empty\n"; return; }
        Node *temp = head;
        do {
            cout << temp->data << " ";
            temp = temp->next;
        } while(temp != head);
        cout << endl;
    }
};

///
void display() {
        if (head == NULL) return;
        Node* temp = head;

        do {
            cout << temp->data << " ";
            temp = temp->next;
        } while (temp != head);

        cout << head->data; 
        cout << endl;
    }


///Q2
void display(Node* head) {
    if (head == NULL) {
        cout << "List is empty";
        return;
    }
    Node* temp = head;
    while (temp->next != head) {
        cout << temp->data << " ";
        temp = temp->next;
    }
    cout << temp->data << " " << head->data;
}
///Q3
//Circular
int size() {
        if (head == NULL) return 0;
        int c = 0;
        Node* temp = head;
        do {
            c++;
            temp = temp->next;
        } while (temp != head);
        return c;
    }

//Doubly
int size() {
        int c = 0;
        DNode* t = head;
        while (t != NULL) {
            c++;
            t = t->next;
        }
        return c;
    }
///Q4
bool isPalindrome() {
        if (head == NULL) return true;

        DNode* left = head;
        DNode* right = head;

        while (right->next != NULL)
            right = right->next;

        while (left != right && right->next != left) {
            if (left->data != right->data)
                return false;
            left = left->next;
            right = right->prev;
        }
        return true;
    }
};

//Q5
bool isCircular(Node* head) {
    if (head == NULL) 
        return true;   

    Node* temp = head->next;
     while (temp != NULL && temp != head) {
        temp = temp->next;
    }
    return (temp == head);
}