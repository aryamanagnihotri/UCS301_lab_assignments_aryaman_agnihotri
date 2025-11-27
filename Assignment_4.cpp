#include <iostream>
using namespace std;
#define SIZE 100
//Q1
class Queue {
    int arr[SIZE];
    int front, rear;
public:
    Queue() { front = -1; rear = -1; }

    bool isEmpty() { return front == -1; }
    bool isFull() { return rear == SIZE - 1; }

    void enqueue(int val) {
        if (isFull()) cout << "Queue Overflow!\n";
        else {
            if (front == -1) front = 0;
            arr[++rear] = val;
            cout << val << " enqueued.\n";
        }
    }

    void dequeue() {
        if (isEmpty()) cout << "Queue Underflow!\n";
        else {
            cout << arr[front] << " dequeued.\n";
            if (front == rear) front = rear = -1;
            else front++;
        }
    }

    void peek() {
        if (isEmpty()) cout << "Queue is empty!\n";
        else cout << "Front: " << arr[front] << endl;
    }

    void display() {
        if (isEmpty()) cout << "Queue is empty!\n";
        else {
            cout << "Queue: ";
            for (int i = front; i <= rear; i++)
                cout << arr[i] << " ";
            cout << endl;
        }
    }
};

int main() {
    Queue q;
    int choice, val;
    do {
        cout << "\n1 Enqueue\n2 Dequeue\n3 Peek\n4 isEmpty\n5 isFull\n6 Display\n0 Exit\nEnter choice: ";
        cin >> choice;
        switch (choice) {
            case 1: cout << "Enter value: "; cin >> val; q.enqueue(val); break;
            case 2: q.dequeue(); break;
            case 3: q.peek(); break;
            case 4: cout << (q.isEmpty() ? "Empty\n" : "Not Empty\n"); break;
            case 5: cout << (q.isFull() ? "Full\n" : "Not Full\n"); break;
            case 6: q.display(); break;
        }
    } while (choice != 0);
}
//Q2
class CircularQueue {
    int arr[SIZE];
    int front, rear;
public:
    CircularQueue() { front = rear = -1; }

    bool isEmpty() { return front == -1; }
    bool isFull() { return (rear + 1) % SIZE == front; }

    void enqueue(int val) {
        if (isFull()) cout << "Circular Queue Full\n";
        else {
            if (front == -1) front = 0;
            rear = (rear + 1) % SIZE;
            arr[rear] = val;
            cout << val << " enqueued.\n";
        }
    }

    void dequeue() {
        if (isEmpty()) cout << "Circular Queue Empty\n";
        else {
            cout << arr[front] << " dequeued.\n";
            if (front == rear) front = rear = -1;
            else front = (front + 1) % SIZE;
        }
    }

    void peek() {
        if (isEmpty()) cout << "Empty\n";
        else cout << "Front: " << arr[front] << endl;
    }

    void display() {
        if (isEmpty()) cout << "Empty\n";
        else {
            cout << "Circular Queue: ";
            int i = front;
            while (true) {
                cout << arr[i] << " ";
                if (i == rear) break;
                i = (i + 1) % SIZE;
            }
            cout << endl;
        }
    }
};

int main() {
    CircularQueue cq;
    int choice, val;
    do {
        cout << "\n1 Enqueue\n2 Dequeue\n3 Peek\n4 isEmpty\n5 isFull\n6 Display\n0 Exit\nEnter choice: ";
        cin >> choice;
        switch (choice) {
            case 1: cout << "Enter value: "; cin >> val; cq.enqueue(val); break;
            case 2: cq.dequeue(); break;
            case 3: cq.peek(); break;
            case 4: cout << (cq.isEmpty() ? "Empty\n" : "Not Empty\n"); break;
            case 5: cout << (cq.isFull() ? "Full\n" : "Not Full\n"); break;
            case 6: cq.display(); break;
        }
    } while (choice != 0);
}
///Q3
void interleaveQueue(queue<int> &q) {
    int size = q.size();
    stack<int> s;

    for (int i = 0; i < size/2; i++) {
        s.push(q.front());
        q.pop();
    }
    while (!s.empty()) {
        q.push(s.top());
        s.pop();
    }
    for (int i = 0; i < size/2; i++) {
        q.push(q.front());
        q.pop();
    }
    for (int i = 0; i < size/2; i++) {
        s.push(q.front());
        q.pop();
    }
    while (!s.empty()) {
        q.push(s.top()); s.pop();
        q.push(q.front()); q.pop();
    }
}

int main() {
    queue<int> q;
    q.push(4); q.push(7); q.push(11); q.push(20); q.push(5); q.push(9);

    interleaveQueue(q);

    cout << "Output: ";
    while (!q.empty()) {
        cout << q.front() << " ";
        q.pop();
    }
}
//Q4
int main() {
    string s = "aabc";
    int freq[26] = {0};
    queue<char> q;

    for (char ch : s) {
        freq[ch - 'a']++;
        q.push(ch);

        while (!q.empty() && freq[q.front() - 'a'] > 1)
            q.pop();

        if (q.empty()) cout << "-1 ";
        else cout << q.front() << " ";
    }
}
//Q5a
class Stack {
    queue<int> q1, q2;
public:
    void push(int x) {
        q2.push(x);
        while (!q1.empty()) {
            q2.push(q1.front());
            q1.pop();
        }
        swap(q1, q2);
    }

    void pop() {
        if (q1.empty()) cout << "Stack Empty\n";
        else q1.pop();
    }

    int top() { return q1.front(); }
};
//Q5b
class StackSingle {
    queue<int> q;
public:
    void push(int x) {
        int size = q.size();
        q.push(x);
        while (size--) {
            q.push(q.front());
            q.pop();
        }
    }

    void pop() {
        if (!q.empty()) q.pop();
    }

    int top() { return q.front(); }
};