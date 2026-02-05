#include <bits/stdc++.h>

using namespace std;

struct TreeNode
{
    TreeNode *left;
    TreeNode *right;
    int height;
    int val;

    TreeNode(int v)
    {
        this->val = v;
        height = 1;
        left = right = NULL;
    }
};

int getH(TreeNode *root)
{

    if (root == NULL)
        return 0;

    return root->height;
}

int getBalance(TreeNode *root)
{
    if (root == NULL)
        return 0;
    return getH(root->left) - getH(root->right);
}

TreeNode *rightRotate(TreeNode *root)
{
    TreeNode *x = root->left;
    TreeNode *t2 = x->right;

    x->right = root;
    root->left = t2;

    root->height = max(getH(root->left), getH(root->right));
    x->height = max(getH(x->left), getH(x->right));

    return x;
}

TreeNode *leftRotate(TreeNode *root)
{
    TreeNode *x = root->right;
    TreeNode *t2 = x->left;

    x->left = root;
    root->right = t2;

    root->height = max(getH(root->left), getH(root->right));
    x->height = max(getH(x->left), getH(x->right));

    return x;
}

TreeNode *insert(TreeNode *root, int key)
{
    if (root == NULL)
        return new TreeNode(key);

    if (key < root->val)
        root->left = insert(root->left, key);
    else if (key > root->val)
        root->right = insert(root->right, key);
    else
        return root;

    root->height = 1 + max(getH(root->left), getH(root->right));

    int balance = getBalance(root);

    // LL Case
    if (balance > 1 && key < root->left->val)
        return rightRotate(root);

    // RR Case
    if (balance < -1 && key > root->right->val)
        return leftRotate(root);

    // LR Case
    if (balance > 1 && key > root->left->val)
    {
        root->left = leftRotate(root->left);
        return rightRotate(root);
    }

    // RL Case
    if (balance < -1 && key < root->right->val)
    {
        root->right = rightRotate(root->right);
        return leftRotate(root);
    }

    return root;
}

void inorder(TreeNode *root)
{
    if (root != NULL)
    {
        inorder(root->left);
        cout << root->val << " ";
        inorder(root->right);
    }
}

int main()
{
    TreeNode *root = NULL;
    root = insert(root, 10);
    root = insert(root, 20);
    root = insert(root, 30);
    root = insert(root, 40);
    root = insert(root, 50);
    root = insert(root, 25);

    cout << "Inorder traversal of the AVL Tree is:\n";
    inorder(root);
    cout << endl;

    return 0;
}
