#include <bits/stdc++.h>
using namespace std;

struct Node
{
    Node *next;
    int val;
    Node(int v)
    {
        next = nullptr;
        val = v;
    }
};

struct Stack
{
    int sz = 0;
    Node *head = nullptr;

    void pop()
    {
        if (!sz)
        {
            cout << "Stack empty" << endl;
            return;
        }
        Node *temp = head;
        head = head->next;
        delete temp;
        sz--;
    }

    void push(int val)
    {
        Node *temp = new Node(val);
        temp->next = head;
        head = temp;
        sz++;
    }

    int top()
    {
        if (!sz)
        {
            cout << "Stack empty" << endl;
            return -1;
        }
        return head->val;
    }

    bool empty()
    {
        return sz == 0;
    }

    int getSize()
    {
        return sz;
    }

    // For physical reversal later
    Node *getHead()
    {
        return head;
    }

    void setHead(Node *h)
    {
        head = h;
    }
};

struct Queue
{
    Stack s1, s2;

    void enqueue(int val)
    {
        cout << "Enqueue: " << val << endl;
        s1.push(val);
    }

    void dequeue()
    {
        if (s2.empty())
        {
            while (!s1.empty())
            {
                s2.push(s1.top());
                s1.pop();
            }
        }
        if (s2.empty())
        {
            cout << "Queue empty, cannot dequeue" << endl;
            return;
        }
        cout << "Dequeue: " << s2.top() << endl;
        s2.pop();
    }

    int front()
    {
        if (s2.empty())
        {
            while (!s1.empty())
            {
                s2.push(s1.top());
                s1.pop();
            }
        }
        if (s2.empty())
        {
            cout << "Queue empty" << endl;
            return -1;
        }
        return s2.top();
    }

    bool empty()
    {
        return s1.empty() && s2.empty();
    }

    void logicalReversePrint()
    {
        cout << "\nLogical Reverse Queue: ";
        vector<int> elements;
        while (!empty())
        {
            elements.push_back(front());
            dequeue();
        }
        reverse(elements.begin(), elements.end());
        for (int x : elements)
            cout << x << " ";
        cout << endl;
    }

    void physicalReverse()
    {
        cout << "\nPerforming Physical Reversal of Queue..." << endl;

        while (!s2.empty())
        {
            s1.push(s2.top());
            s2.pop();
        }

        Node *prev = nullptr;
        Node *curr = s1.getHead();
        Node *nxt = nullptr;

        while (curr != nullptr)
        {
            nxt = curr->next;
            curr->next = prev;
            prev = curr;
            curr = nxt;
        }

        s1.setHead(prev);

        cout << "Queue after physical reversal (top of s1 = front): ";
        Node *temp = s1.getHead();
        while (temp != nullptr)
        {
            cout << temp->val << " ";
            temp = temp->next;
        }
        cout << endl;
    }
};

int main()
{
    srand(time(0));

    Queue q;

    cout << "=== Enqueueing 50 random elements ===" << endl;
    for (int i = 0; i < 50; i++)
    {
        int val = rand() % 100 + 1;
        q.enqueue(val);
    }

    cout << "\n=== Performing 10 random dequeues ===" << endl;
    for (int i = 0; i < 10; i++)
    {
        q.dequeue();
    }

    cout << "\nFront element now: " << q.front() << endl;

    q.physicalReverse();
    q.logicalReversePrint();

    return 0;
}
