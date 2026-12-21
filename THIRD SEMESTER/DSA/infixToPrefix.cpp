
#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

class Stack
{
private:
    struct Node
    {
        char data;
        Node* next;
    };

    Node* top;

public:
    Stack()
    {
        top = nullptr;
    }

    bool isEmpty()
    {
        return top == nullptr;
    }

    void push(char value)
    {
        Node* newNode = new Node;
        newNode->data = value;
        newNode->next = top;
        top = newNode;
    }

    void pop()
    {
        if (isEmpty())
            return;

        Node* temp = top;
        top = top->next;
        delete temp;
    }

    char peek()
    {
        if (isEmpty())
            return '\0';

        return top->data;
    }

    ~Stack()
    {
        while (!isEmpty())
            pop();
    }
};

int precedence(char ch)
{
    if (ch == '^')
        return 3;

    if (ch == '*' || ch == '/' || ch == '%')
        return 2;

    if (ch == '+' || ch == '-')
        return 1;

    return 0;
}

string infixToPostfix(string expression)
{
    Stack s;
    string result = "";

    for (int i = 0; i < expression.length(); i++)
    {
        char ch = expression[i];

        if ((ch >= 'A' && ch <= 'Z') ||
            (ch >= 'a' && ch <= 'z') ||
            (ch >= '0' && ch <= '9'))
        {
            result += ch;
        }

        else if (ch == '(')
        {
            s.push(ch);
        }

        else if (ch == ')')
        {
            while (!s.isEmpty() && s.peek() != '(')
            {
                result += s.peek();
                s.pop();
            }

            if (!s.isEmpty())
                s.pop();
        }

        else
        {
            while (!s.isEmpty() && s.peek() != '(' &&
                   precedence(s.peek()) > precedence(ch))
            {
                result += s.peek();
                s.pop();
            }

            s.push(ch);
        }
    }

    while (!s.isEmpty())
    {
        result += s.peek();
        s.pop();
    }

    return result;
}

string infixToPrefix(string expression)
{
    reverse(expression.begin(), expression.end());

    for (int i = 0; i < expression.length(); i++)
    {
        if (expression[i] == '(')
            expression[i] = ')';

        else if (expression[i] == ')')
            expression[i] = '(';
    }

    string postfix = infixToPostfix(expression);

    reverse(postfix.begin(), postfix.end());

    return postfix;
}

int main()
{
    string expression;

    cout << "Enter Infix Expression: ";
    cin >> expression;

    cout << "Prefix Expression: "
         << infixToPrefix(expression);

    return 0;
}
