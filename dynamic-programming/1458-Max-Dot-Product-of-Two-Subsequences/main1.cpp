#include <algorithm>
#include <cassert>
#include <vector>

using namespace std;

class Solution {
public:
    int maxDotProduct(vector<int>& nums1, vector<int>& nums2) {
        const int max1 = ranges::max(nums1), min1 = ranges::min(nums1), max2 = ranges::max(nums2), min2 = ranges::min(nums2);
        if (max1 < 0 && min2 > 0) return max1 * min2;
        if (max2 < 0 && min1 > 0) return max2 * min1;
        vector<int> dp(nums2.size() + 1);
        for (const int num : nums1) for (int j = 1, diag = 0, n = nums2.size(); j <= n; ++j) { const int up = dp[j]; dp[j] = max({up, dp[j - 1], diag + num * nums2[j - 1]}); diag = up; }
        return dp.back();   
    }
};

int main()
{
    Solution s;
    vector<int> nums11 = {2, 1, -2, 5};
    vector<int> nums21 = {3, 0, -6};
    assert(s.maxDotProduct(nums11, nums21) == 18);
    vector<int> nums12 = {3, -2};
    vector<int> nums22 = {2, -6, 7};
    assert(s.maxDotProduct(nums12, nums22) == 21);
    vector<int> nums13 = {-1, -1};
    vector<int> nums23 = {1, 1};
    assert(s.maxDotProduct(nums13, nums23) == -1);
    return 0;
}
