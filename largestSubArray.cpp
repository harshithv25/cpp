#include <bits/stdc++.h>
using namespace std;

void subArr(vector<int> &arr, int target)
{
    int maxSubArr = 0;
    int currSubArr = 0;
    int currSubArrSum = 0;
    int st = 0;
    while (st < arr.size())
    {
        currSubArrSum += arr.at(st);

        if (currSubArrSum == target)
        {
            maxSubArr = max(maxSubArr, currSubArr);
        }

        if (currSubArrSum < 0 && currSubArr != 0)
        {
            cout << "here at" << st << endl;
            currSubArrSum = 0;
            continue;
        }
        else
        {
            currSubArr++;

            st++;
        }
    }

    cout << "Max subarray with sum " << target << " is: " << maxSubArr << endl;
}

int main()
{
    vector<int> arr = {1, 1, 5, 1, 1, -10, 20, 9};

    subArr(arr, 10);

    return 0;
}