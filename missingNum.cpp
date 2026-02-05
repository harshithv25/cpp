#include <bits/stdc++.h>
using namespace std;

int partition(vector<int> &arr, int st, int end)
{
    int idx = st - 1;
    int j = st;

    while (j < end)
    {
        if (arr.at(j) <= arr.at(end))
        {
            idx++;
            swap(arr.at(idx), arr.at(j));
        }
        j++;
    }
    idx++;
    swap(arr.at(idx), arr.at(j));

    return idx;
}

void qS(vector<int> &arr, int st, int end)
{
    if (st < end)
    {
        int pivIndex = partition(arr, st, end);

        qS(arr, st, pivIndex - 1);
        qS(arr, pivIndex + 1, end);
    }
}

int main()
{
    vector<int> arr = {0, 1, 2, 3, 5, 6, 7, 8};

    qS(arr, 0, arr.size() - 1);

    int missingNum = arr.size();

    int i = 0, j = i + 1;

    while(i<arr.size()){
        if (arr.at(j) - arr.at(i) != 1){
            missingNum = j;
        }
        i++;
        j++;
    }

    return 0;
}