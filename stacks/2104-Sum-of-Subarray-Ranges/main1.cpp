#include <cassert>
#include <vector>

using namespace std;

class Solution {
public:
    long long subArrayRanges(vector<int>& nums) {
        long long res = 0;
        vector<int> mx, mn;
        for (int i = 0, n = nums.size(); i <= n; ++i) {
            while (!mx.empty() && (i == n || nums[mx.back()] <= nums[i])) { const int m = mx.back(); mx.pop_back(); res += (long long)nums[m] * (m - (mx.empty() ? -1 : mx.back())) * (i - m); }
            while (!mn.empty() && (i == n || nums[mn.back()] >= nums[i])) { const int m = mn.back(); mn.pop_back(); res -= (long long)nums[m] * (m - (mn.empty() ? -1 : mn.back())) * (i - m); }
            mx.push_back(i); mn.push_back(i);
        }
        return res;
    }
};

int main()
{
    Solution s;
    vector<int> nums1 = {1, 2, 3};
    assert(s.subArrayRanges(nums1) == 4);
    vector<int> nums2 = {1, 3, 3};
    assert(s.subArrayRanges(nums2) == 4);
    vector<int> nums3 = {4, -2, -3, 4, 1};
    assert(s.subArrayRanges(nums3) == 59);
    return 0;
}
