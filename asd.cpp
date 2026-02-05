#include <bits/stdc++.h>
using namespace std;

class Solution
{
public:
    vector<double> medianSlidingWindow(vector<int> &nums, int k)
    {
        vector<double> ans;

        int t = k - 1;

        for (int i = 0; i < nums.size() - k + 1; i++)
        {
            sort(nums.at(i), nums.at(t));
            if (t - i % 2 == 0)
            {
                ans.push_back(nums[(t - i) / 2]);
            }
            else
            {
                ans.push_back((nums[(t - i) / 2] + nums[((t - i) / 2) + 1]) / 2.0);
            }
            t++;
        }

        return ans;
    }
};