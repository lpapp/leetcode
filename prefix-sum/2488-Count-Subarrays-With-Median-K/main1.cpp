#include <algorithm>
#include <cassert>
#include <vector>

using namespace std;

class Solution {
public:
    int countSubarrays(vector<int>& nums, int k) {
        const int n = nums.size(), p = ranges::find(nums, k) - nums.begin();
        const int left = p, right = n - p - 1, m = min(left, right), step = right <= left ? 1 : -1;
        vector<int> cnt(2 * m + 1);
        int res = 1;
        for (int j = p + step, b = 0, c = 0; c < m; j += step, ++c) { b += nums[j] > k ? 1 : -1; res += b >= 0 && b <= 1; ++cnt[b + m]; }
        for (int j = p - step, b = 0, c = 0, len = max(left, right); c < len; j -= step, ++c) {
            b += nums[j] > k ? 1 : -1;
            res += b >= 0 && b <= 1;
            if (-b >= -m && -b <= m) res += cnt[-b + m];
            if (1 - b >= -m && 1 - b <= m) res += cnt[1 - b + m];
        }
        return res;
    }
};  

int main()
{
    Solution s;
    vector<int> nums1 = {3, 2, 1, 4, 5};
    assert(s.countSubarrays(nums1, 4) == 3);
    vector<int> nums2 = {2, 3, 1};
    assert(s.countSubarrays(nums2, 3) == 1);
    return 0;
}
