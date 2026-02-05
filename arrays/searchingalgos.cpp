#include <bits/stdc++.h>

using namespace std;

int binarySearch(vector<int> &elem, int key)
{
    int n = elem.size();
    int low = 0;
    int high = n - 1;

    while (low <= high)
    {
        int mid = low + (high - low) / 2;

        if (key < elem[mid])
        {
            high = mid - 1;
        }
        else if (key > elem[mid])
        {
            low = mid + 1;
        }
        else if (key == elem[mid])
        {
            return mid;
        }
    }

    return -1;
}

int jumpSearch(vector<int> &elem, int key)
{
    int n = elem.size();
    int step = sqrt(n);
    int prev = 0;

    while (elem[min(step, n) - 1] < key)
    {
        prev = step;
        step += sqrt(n);

        if (prev >= n)
        {
            return -1;
        }
    }

    while (elem[prev] < key)
    {
        prev++;
        if (prev == min(step, n))
            return -1;
    }

    if (elem[prev] == key)
        return prev;

    return -1;
}

int main()
{
    vector<int> elem = {1, 3, 6, 13, 5, 23, 20, 10, 56, 34, 32};

    int idx = binarySearch(elem, 6);

    cout << idx << endl;

    return 0;
}