#include <bits/stdc++.h>
using namespace std;

struct Node
{
    int key;
    Node *left;
    Node *right;
    Node(int val) : key(val), left(nullptr), right(nullptr) {}
};

class BST
{
public:
    Node *root;
    BST() : root(nullptr) {}

    Node *insert(Node *node, int key)
    {
        if (!node)
            return new Node(key);
        if (key < node->key)
            node->left = insert(node->left, key);
        else
            node->right = insert(node->right, key);
        return node;
    }

    Node *findMin(Node *node)
    {
        while (node && node->left)
            node = node->left;
        return node;
    }

    Node *deleteNode(Node *node, int key)
    {
        if (!node)
            return node;
        if (key < node->key)
            node->left = deleteNode(node->left, key);
        else if (key > node->key)
            node->right = deleteNode(node->right, key);
        else
        {
            if (!node->left)
            {
                Node *temp = node->right;
                delete node;
                return temp;
            }
            else if (!node->right)
            {
                Node *temp = node->left;
                delete node;
                return temp;
            }
            Node *temp = findMin(node->right); // inorder successor of the node is the left most element of the right subtree which has 1 or 0 children
            node->key = temp->key;
            node->right = deleteNode(node->right, temp->key);
        }
        return node;
    }

    void inorder(Node *node)
    {
        if (!node)
            return;
        inorder(node->left);
        cout << node->key << " ";
        inorder(node->right);
    }

    void storeInorder(Node *node, vector<int> &keys)
    {
        if (!node)
            return;
        storeInorder(node->left, keys);
        keys.push_back(node->key);
        storeInorder(node->right, keys);
    }

    void replaceWithSuccessor()
    {
        vector<int> keys;
        storeInorder(root, keys);
        for (size_t i = 0; i + 1 < keys.size(); ++i)
            replaceKey(root, keys[i], keys[i + 1]);
        root = deleteNode(root, keys.back());
    }

    void replaceKey(Node *node, int oldKey, int newKey)
    {
        if (!node)
            return;
        if (oldKey < node->key)
            replaceKey(node->left, oldKey, newKey);
        else if (oldKey > node->key)
            replaceKey(node->right, oldKey, newKey);
        else
            node->key = newKey;
    }
};

int main()
{
    srand(time(0));
    BST tree;
    vector<int> nums;

    cout << "Generated Numbers: ";
    for (int i = 0; i < 25; ++i)
    {
        int val = rand() % 101;
        nums.push_back(val);
        cout << val << " ";
        tree.root = tree.insert(tree.root, val);
    }
    cout << "\n\nInitial BST (Inorder): ";
    tree.inorder(tree.root);
    cout << endl;

    vector<int> positions = {9, 14, 19};
    for (int i = 0; i < (int)positions.size(); ++i)
    {
        if (positions[i] < (int)nums.size())
        {
            cout << "\n\nDeleting " << (positions[i] + 1)
                 << "th inserted number (" << nums[positions[i]] << ")..." << endl;
            tree.root = tree.deleteNode(tree.root, nums[positions[i]]);
            cout << "BST after deletion (Inorder): ";
            tree.inorder(tree.root);
            cout << endl;
        }
    }

    cout << "\n\nReplacing each key with its successor and deleting largest..." << endl;
    tree.replaceWithSuccessor();

    cout << "BST after replacement (Inorder): ";
    tree.inorder(tree.root);
    cout << endl;

    return 0;
}
