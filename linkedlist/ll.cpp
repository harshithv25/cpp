#include <bits/stdc++.h>
using namespace std;

struct Node
{
    int val;
    Node *next;

    Node(int val, Node *ptr = nullptr) : val(val), next(ptr) {}
};

// Utility function to print the linked list
void printList(Node *head)
{
    Node *curr = head;
    while (curr)
    {
        cout << curr->val << " -> ";
        curr = curr->next;
    }
    cout << "NULL\n";
}

// Build a simple linked list with random values
void buildSLL(Node *head, int nodes)
{
    Node *curr = head;
    for (int i = 0; i < nodes; i++)
    {
        int val = rand() % 100; // random number
        Node *newNode = new Node(val);
        curr->next = newNode;
        curr = newNode;
    }
}

// Insert node at nth position (1-based index)
void insertAtPosition(Node *&head, int pos, int val)
{
    Node *newNode = new Node(val);
    if (pos == 1)
    {
        newNode->next = head;
        head = newNode;
        return;
    }

    Node *curr = head;
    for (int i = 1; curr != nullptr && i < pos - 1; i++)
        curr = curr->next;

    if (!curr)
        return; // position out of range

    newNode->next = curr->next;
    curr->next = newNode;
}

// Delete node at nth position (1-based index)
void deleteAtPosition(Node *&head, int pos)
{
    if (!head)
        return;

    Node *temp = head;

    if (pos == 1)
    {
        head = head->next;
        delete temp;
        return;
    }

    Node *prev = nullptr;
    for (int i = 1; temp != nullptr && i < pos; i++)
    {
        prev = temp;
        temp = temp->next;
    }

    if (!temp)
        return; // position out of range

    prev->next = temp->next;
    delete temp;
}

// Delete a node by value
void deleteByValue(Node *&head, int val)
{
    if (!head)
        return;

    if (head->val == val)
    {
        Node *temp = head;
        head = head->next;
        delete temp;
        return;
    }

    Node *curr = head;
    while (curr->next && curr->next->val != val)
        curr = curr->next;

    if (curr->next)
    {
        Node *temp = curr->next;
        curr->next = curr->next->next;
        delete temp;
    }
}

// Insert after a node with a given value
void insertAfterValue(Node *head, int afterVal, int newVal)
{
    Node *curr = head;
    while (curr && curr->val != afterVal)
        curr = curr->next;

    if (!curr)
        return; // value not found

    Node *newNode = new Node(newVal);
    newNode->next = curr->next;
    curr->next = newNode;
}

// Find the middle element (slow and fast pointers)
Node *findMiddle(Node *head)
{
    if (!head)
        return nullptr;

    Node *slow = head;
    Node *fast = head;

    while (fast && fast->next)
    {
        slow = slow->next;
        fast = fast->next->next;
    }
    return slow;
}

// Reverse a linked list
Node *reverseList(Node *head)
{
    Node *prev = nullptr;
    Node *curr = head;
    Node *next = nullptr;

    while (curr)
    {
        next = curr->next;
        curr->next = prev;
        prev = curr;
        curr = next;
    }
    return prev;
}

// Check if the linked list is a palindrome (no stack or string)
bool isPalindrome(Node *head)
{
    if (!head || !head->next)
        return true;

    // Find middle
    Node *slow = head;
    Node *fast = head;
    while (fast && fast->next)
    {
        slow = slow->next;
        fast = fast->next->next;
    }

    // Reverse second half
    Node *secondHalf = reverseList(slow);
    Node *firstHalf = head;
    Node *copySecond = secondHalf; // for restoring later if needed

    bool result = true;
    while (secondHalf)
    {
        if (firstHalf->val != secondHalf->val)
        {
            result = false;
            break;
        }
        firstHalf = firstHalf->next;
        secondHalf = secondHalf->next;
    }

    // Optional: restore original list order
    reverseList(copySecond);

    return result;
}

// Find kth node from the end (two-pointer approach)
Node *findKthFromEnd(Node *head, int k)
{
    Node *first = head;
    Node *second = head;

    // Move first k steps ahead
    for (int i = 0; i < k; i++)
    {
        if (!first)
            return nullptr; // k > length
        first = first->next;
    }

    // Move both until first reaches end
    while (first)
    {
        first = first->next;
        second = second->next;
    }

    return second;
}

Node *getMiddle(Node *head)
{
    if (!head)
        return head;

    Node *slow = head;
    Node *fast = head->next;

    while (fast && fast->next)
    {
        slow = slow->next;
        fast = fast->next->next;
    }

    return slow;
}

Node *mergeSortedLists(Node *left, Node *right)
{
    if (!left)
        return right;
    if (!right)
        return left;

    Node *result = nullptr;

    if (left->val <= right->val)
    {
        result = left;
        result->next = mergeSortedLists(left->next, right);
    }
    else
    {
        result = right;
        result->next = mergeSortedLists(left, right->next);
    }

    return result;
}

Node *mergeSort(Node *head)
{
    if (!head || !head->next)
        return head;

    Node *middle = getMiddle(head);
    Node *rightHalf = middle->next;
    middle->next = nullptr;

    Node *left = mergeSort(head);
    Node *right = mergeSort(rightHalf);

    return mergeSortedLists(left, right);
}

int main()
{
    srand(time(0));

    // Create initial head node
    Node *head = new Node(rand() % 100);
    buildSLL(head, 5);
    cout << "Initial linked list:\n";
    printList(head);

    insertAtPosition(head, 3, 99);
    cout << "\nAfter inserting 99 at position 3:\n";
    printList(head);

    deleteAtPosition(head, 2);
    cout << "\nAfter deleting node at position 2:\n";
    printList(head);

    insertAfterValue(head, head->next->val, 77);
    cout << "\nAfter inserting 77 after value of second node:\n";
    printList(head);

    Node *mid = findMiddle(head);
    if (mid)
        cout << "\nMiddle element: " << mid->val << endl;

    cout << "\nIs palindrome? " << (isPalindrome(head) ? "Yes" : "No") << endl;

    int k = 2;
    Node *kth = findKthFromEnd(head, k);
    if (kth)
        cout << "\n"
             << k << "th node from the end: " << kth->val << endl;

    cout << "\nReversing the linked list:\n";
    head = reverseList(head);
    printList(head);

    return 0;
}
