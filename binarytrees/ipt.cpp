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

vector<int> preorder(TreeNode *root)
{
    vector<int> r;

    if (root == NULL)
        return r;

    stack<TreeNode *> st;

    st.push(root);

    while (!st.empty())
    {
        TreeNode *curr = st.top();
        st.pop();

        if (curr->right != NULL)
            st.push(curr->right);
        if (curr->left != NULL)
            st.push(curr->left);

        r.push_back(curr->val);
    }
}

vector<int> postorder(TreeNode *root)
{
    vector<int> r;

    if (root == NULL)
        return r;

    stack<TreeNode *> st1;
    stack<TreeNode *> st2;

    st1.push(root);

    while (!st1.empty())
    {
        TreeNode *curr = st1.top();
        st1.pop();
        if (curr->left != NULL)
        {
            st1.push(curr->left);
        }
        if (curr->right != NULL)
        {
            st1.push(curr->right);
        }
        st2.push(curr);
    }
    while (!st2.empty())
    {
        r.push_back(st2.top()->val);
        st2.pop();
    }

    return r;
}

vector<int> postorderStack(TreeNode *root)
{
    vector<int> post;

    if (root == NULL)
        return post;

    stack<TreeNode *> st;

    TreeNode *curr = root;
    TreeNode *temp;
    while (curr != NULL || !st.empty())
    {
        if (curr != NULL)
        {
            st.push(curr);
            curr = curr->left;
        }

        else
        {
            temp = st.top()->right;
            if (temp == NULL)
            {
                temp = st.top();
                st.pop();
                post.push_back(temp->val);
                while (!st.empty() && temp == st.top()->right)
                {
                    temp = st.top();
                    st.pop();
                    post.push_back(temp->val);
                }
            }
            else
                curr = temp;
        }
    }

    return post;
}

vector<int> inorder(TreeNode *root)
{
    vector<int> r;

    if (root == NULL)
        return r;

    stack<TreeNode *> st;

    TreeNode *node = root;

    while (true)
    {
        if (node != NULL)
        {
            st.push(node);
            node = node->left;
        }
        else
        {
            if (st.empty())
                break;
            node = st.top();
            st.pop();
            r.push_back(node->val);
            node = node->right;
        }
    }

    return r; 
}

int main()
{

    return 0;
}