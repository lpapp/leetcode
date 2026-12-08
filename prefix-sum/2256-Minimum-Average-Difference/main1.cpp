#include <cassert>
#include <numeric>
#include <vector>

using namespace std;

class Solution {
public:
    int minimumAverageDifference(vector<int>& nums) {
        long long prefix = 0, suffix = accumulate(nums.cbegin(), nums.cend(), 0LL), minDiff = LLONG_MAX;
        int res = 0;
        for (int i = 0, n = nums.size(); i < n; ++i) {
            prefix += nums[i]; suffix -= nums[i];
            const long long diff = abs(prefix / (i + 1) - (i + 1 < n ? suffix / (n - i - 1) : 0));
            if (diff < minDiff) { res = i; minDiff = diff; }
        }
        return res;
    }
};

int main()
{
    Solution s;
    vector<int> nums1 = {2, 5, 3, 9, 5, 3};
    assert(s.minimumAverageDifference(nums1) == 3);
    vector<int> nums2 = {0};
    assert(s.minimumAverageDifference(nums2) == 0);
    return 0;
}
