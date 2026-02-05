#include <bits/stdc++.h>
using namespace std;

int fashionable()
{

    int size = 0;

    cin >> size;

    vector<int> arr(size);

    for (int i = 0; i < size; i++)
    {
        cin >> arr[i];
    }

    sort(arr.begin(), arr.end());

    for (int i = 0; i < size; i++)
    {
        arr[i] = arr[i] % 2;
    }

    int i = 0;
    int j = size - 1;
    int minCount = 100;

    while ((arr[i] + arr[j]) % 2 != 0)
    {
        int p = i;
        int q = j;
        int leftC = 0;
        int rightC = 0;
        if (arr[j] == 1)
        {
            while (arr[p] != 1)
            {
                p++;
                leftC++;
            }
        }
        else
        {
            while (arr[p] != 0)
            {
                p++;
                leftC++;
            }
        }

        if (arr[i] == 0)
        {
            while (arr[q] != 1)
            {
                q--;
                rightC++;
            }
        }
        else
        {
            while (arr[q] != 0)
            {
                q--;
                rightC++;
            }
        }

        if (rightC > leftC)
        {
            i = p;

            minCount = leftC - 1;
        }
        else
        {
            j = q;

            minCount = rightC - 1;
        }
    }

    return minCount;
}

int main()
{

    int testcases;

    cout << "Enter the testcases" << endl;

    cin >> testcases;

    while (testcases--)
    {
        int ans = fashionable();

        cout << ans << endl;
    }

    return 0;
}