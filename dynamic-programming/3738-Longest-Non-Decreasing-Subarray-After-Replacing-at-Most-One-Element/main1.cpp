#include <cassert>
#include <vector>

using namespace std;

class Solution {
public:
    int longestSubarray(vector<int>& nums) {
        int res = 0;
        for (int index = 0, size = nums.size(), leftLength = 0, runEnd = 0; index < size; ++index) {
            int rightLength = 0;
            if (index + 1 < size) {
                if (runEnd <= index + 1) for (runEnd = index + 2; runEnd < size && nums[runEnd] >= nums[runEnd - 1]; ) ++runEnd;
                rightLength = runEnd - index - 1;
            }
            const bool canBridge = !index || index + 1 == size || nums[index - 1] <= nums[index + 1];
            res = max(res, canBridge ? leftLength + rightLength + 1 : max(leftLength, rightLength) + 1);
            leftLength = index && nums[index] >= nums[index - 1] ? leftLength + 1 : 1;
        }
        return res;
    }
};

int main()
{
    Solution s;
    vector<int> nums1 = {1, 2, 3, 1, 2};
    assert(s.longestSubarray(nums1) == 4);
    vector<int> nums2 = {2, 2, 2, 2, 2};
    assert(s.longestSubarray(nums2) == 5);
    return 0;
}
