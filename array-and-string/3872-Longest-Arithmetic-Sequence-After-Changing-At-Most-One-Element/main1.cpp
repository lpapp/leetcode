#include <cassert>
#include <vector>

using namespace std;

class Solution {
public:
    int longestArithmetic(vector<int>& nums) {
        int res = 3;
        for (int i = 1, leftLength = 1, n = nums.size(); i < n; ++i) {
            if (i + 1 < n && !((nums[i + 1] - nums[i - 1]) & 1)) {
                const int step = (nums[i + 1] - nums[i - 1]) / 2;
                if (nums[i] - nums[i - 1] != step) {
                    int rightEnd = i + 1;
                    while (rightEnd + 1 < n && nums[rightEnd + 1] - nums[rightEnd] == step) ++rightEnd;
                    res = max(res, (i > 1 && nums[i - 1] - nums[i - 2] == step ? leftLength : 1) + 1 + rightEnd - i);
                }
            }
            leftLength = i > 1 && nums[i] - nums[i - 1] == nums[i - 1] - nums[i - 2] ? leftLength + 1 : 2;
            res = max(res, min(n, leftLength + 1));
        }
        return res;       
    }
};

int main()
{
    Solution s;
    vector<int> nums1 = {9, 7, 5, 10, 1};
    assert(s.longestArithmetic(nums1) == 5);
    vector<int> nums2 = {1, 2, 6, 7};
    assert(s.longestArithmetic(nums2) == 3);
    return 0;
}
