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

    long long int cnt = INT_MIN;

    sort(arr.begin(), arr.end());

    for (int i = 0; i < sz; i = i + 2)
    {
        int sum = abs(arr[i] - arr[i + 1]);

        cnt = min(sum, cnt);
    }

    cnt = abs(arr[0] - arr[1]);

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