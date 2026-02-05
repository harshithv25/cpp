#include <bits/stdc++.h>

using namespace std;

struct TreeNode
{
    TreeNode *left;
    TreeNode *right;
    int val;

    TreeNode(int v)
    {
        this->val = v;
        left = right = NULL;
    }
};

TreeNode *insert(TreeNode *root, int val)
{

    if (root == NULL)
        return new TreeNode(val);

    if (val < root->val)
    {
        root->left = insert(root->left, val);
    }
    else
    {
        root->right = insert(root->right, val);
    }

    return root;
}

TreeNode *buildBST(vector<int> elems)
{
    TreeNode *root = NULL;

    for (int x : elems)
    {
        root = insert(root, x);
    }

    return root;
}

TreeNode *insertPre(vector<int> &preorder, int &i, int bound)
{
    if (i >= preorder.size() || preorder[i] > bound)
        return NULL;

    TreeNode *root = new TreeNode(preorder[i++]);
    root->left = insertPre(preorder, i, root->val);
    root->right = insertPre(preorder, i, bound);

    return root;
}

TreeNode *buildBSTPre(vector<int> &preorder)
{
    int i = 0;
    return insertPre(preorder, i, INT_MAX);
}

void inorder(TreeNode *root)
{
    if (root == NULL)
        return;

    inorder(root->left);
    cout << root->val << " ";
    inorder(root->right);
}

bool bSearch(TreeNode *root, int key)
{
    if (root == NULL)
        return false;

    if (root->val == key)
        return true;

    if (key < root->val)
    {
        return bSearch(root->left, key);
    }
    else
    {
        return bSearch(root->right, key);
    }

    return true;
}

TreeNode *getInorderSuccessor(TreeNode *root)
{
    while (root->left != NULL && root->right != NULL)
    {
        root = root->left;
    }

    return root;
}

TreeNode *delNode(TreeNode *root, int key)
{
    if (root == NULL)
    {
        return NULL;
    }

    if (key < root->val)
    {
        root->left = delNode(root->left, key);
    }
    else if (key > root->val)
    {
        root->right = delNode(root->right, key);
    }
    else
    {
        if (root->left == NULL)
        {
            TreeNode *temp = root->right;
            delete root;
            return temp;
        }
        else if (root->right == NULL)
        {
            TreeNode *temp = root->left;
            delete root;
            return temp;
        }
        else
        {
            TreeNode *IS = getInorderSuccessor(root->right);
            root->val = IS->val;
            root->right = delNode(root->right, IS->val);
        }
    }

    return root;
}

int main()
{
    vector<int> elems = {1, 3, 4, 5, 9, 10};

    TreeNode *root = buildBST(elems);

    cout << "Tree: " << endl;

    inorder(root);

    cout << endl;

    cout << bSearch(root, 4) << endl;

    return 0;
}