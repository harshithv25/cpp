#include <bits/stdc++.h>
using namespace std;

int onceTwice(vector<int> &arr){
    int needed = 0;
    for (int i = 0; i < arr.size(); i++)
    {
        needed = needed ^ arr.at(i);
    }

    return needed;
}

int main(){
    vector<int> arr = {2, 1, 2, 3, 3};

    cout << onceTwice(arr) << endl;

    return 0;
}