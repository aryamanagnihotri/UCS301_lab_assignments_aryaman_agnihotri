//Q1
#include <iostream>
using namespace std;

#define SIZE 100

class Stack {
    int arr[SIZE];
    int top;
public:
    Stack() { top = -1; }

    void push(int value) {
        if (isFull()) {
            cout << "Stack Overflow!\n";
        } else {
            arr[++top] = value;
            cout << value << " pushed into stack.\n";
        }
    }

    void pop() {
        if (isEmpty()) {
            cout << "Stack Underflow!\n";
        } else {
            cout << arr[top--] << " popped from stack.\n";
        }
    }

    bool isEmpty() {
        return top == -1;
    }

    bool isFull() {
        return top == SIZE - 1;
    }

    void peek() {
        if (isEmpty())
            cout << "Stack is empty!\n";
        else
            cout << "Top element: " << arr[top] << endl;
    }

    void display() {
        if (isEmpty())
            cout << "Stack is empty!\n";
        else {
            cout << "Stack elements are: ";
            for (int i = top; i >= 0; i--)
                cout << arr[i] << " ";
            cout << endl;
        }
    }
};

int main() {
    Stack s;
    int choice, value;

    do {
        cout << "\n----- STACK MENU -----\n";
        cout << "1 Push\n2 Pop\n3 Peek\n4 IsEmpty\n5 IsFull\n6 Display\n0 Exit\nEnter choice: ";
        cin >> choice;

        switch (choice) {
            case 1: cout << "Enter value: "; cin >> value; s.push(value); break;
            case 2: s.pop(); break;
            case 3: s.peek(); break;
            case 4: cout << (s.isEmpty() ? "Stack Empty\n" : "Stack Not Empty\n"); break;
            case 5: cout << (s.isFull() ? "Stack Full\n" : "Stack Not Full\n"); break;
            case 6: s.display(); break;
            case 0: cout << "Exiting...\n"; break;
            default: cout << "Invalid Choice\n";
        }
    } while (choice != 0);

    return 0;
}
//Q2
#include <iostream>
#include <stack>
using namespace std;

int main() {
    string str;
    cout << "Enter string: ";
    cin >> str;

    stack<char> s;

    for (char c : str) s.push(c);

    cout << "Reversed string: ";
    while (!s.empty()) {
        cout << s.top();
        s.pop();
    }
    return 0;
}
//Q3
#include <iostream>
#include <stack>
using namespace std;

bool isBalanced(string exp) {
    stack<char> s;

    for (char ch : exp) {
        if (ch == '(' || ch == '{' || ch == '[') {
            s.push(ch);
        } else if (ch == ')' || ch == '}' || ch == ']') {
            if (s.empty()) return false;
            char top = s.top();
            s.pop();
            if ((ch == ')' && top != '(') ||
                (ch == '}' && top != '{') ||
                (ch == ']' && top != '['))
                return false;
        }
    }
    return s.empty();
}

int main() {
    string exp;
    cout << "Enter expression: ";
    cin >> exp;

    cout << (isBalanced(exp) ? "Balanced" : "Not Balanced");
    return 0;
}
//Q4
#include <iostream>
#include <stack>
using namespace std;

int precedence(char c) {
    if (c == '^') return 3;
    if (c == '*' || c == '/') return 2;
    if (c == '+' || c == '-') return 1;
    return 0;
}

string infixToPostfix(string infix) {
    stack<char> st;
    string postfix = "";

    for (char ch : infix) {
        if (isalnum(ch)) {
            postfix += ch;
        } else if (ch == '(') {
            st.push(ch);
        } else if (ch == ')') {
            while (!st.empty() && st.top() != '(') {
                postfix += st.top(); st.pop();
            }
            st.pop();
        } else {
            while (!st.empty() && precedence(ch) <= precedence(st.top())) {
                postfix += st.top(); st.pop();
            }
            st.push(ch);
        }
    }
    while (!st.empty()) {
        postfix += st.top();
        st.pop();
    }
    return postfix;
}

int main() {
    string infix;
    cout << "Enter infix expression: ";
    cin >> infix;
    cout << "Postfix: " << infixToPostfix(infix);
    return 0;
}
//Q5
#include <iostream>
#include <stack>
using namespace std;

int evaluatePostfix(string postfix) {
    stack<int> st;
    for (char ch : postfix) {
        if (isdigit(ch)) {
            st.push(ch - '0');
        } else {
            int b = st.top(); st.pop();
            int a = st.top(); st.pop();

            switch (ch) {
                case '+': st.push(a + b); break;
                case '-': st.push(a - b); break;
                case '*': st.push(a * b); break;
                case '/': st.push(a / b); break;
                case '^': st.push(pow(a, b)); break;
            }
        }
    }
    return st.top();
}

int main() {
    string postfix;
    cout << "Enter postfix expression: ";
    cin >> postfix;
    cout << "Result: " << evaluatePostfix(postfix);
    return 0;
}

