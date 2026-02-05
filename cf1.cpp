#include <bits/stdc++.h>

using namespace std;

int up()
{
    int sz;

    cin >> sz;

    vector<int> arr(sz);

    for (int i = 0; i < sz; i++)
    {
        cin >> arr[i];
    }

    sort(arr.begin(), arr.end());

    int cnt = 0;
    int ng = 0;

    for (int i = 0; i < sz; i++)
    {
        if (arr[i] == 1)
            break;
        if (arr[i] == -1)
        {
            ng++;
        }
        else
        {
            cnt++;
        }
    }

    if (ng % 2 != 0)
    {
        cnt += 2;
    }

    return cnt;
}

int main()
{
    int cases;

    cin >> cases;

    while (cases--)
    {
        cout << up() << endl;
    }

    return 0;
}