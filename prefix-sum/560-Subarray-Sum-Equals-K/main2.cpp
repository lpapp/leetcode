#include <cassert>
#include <unordered_map>
#include <vector>

using namespace std;

class Solution {
public:
    int subarraySum(vector<int>& nums, int k) {
        unordered_map<int, int> prefixSumCount{{0, 1}};
        int result = 0;
        for (int currentSum = 0, i = 0; i < static_cast<int>(nums.size()); result += prefixSumCount[currentSum - k], ++prefixSumCount[currentSum], ++i) currentSum += nums[i];
        return result;
    }
};

int main()
{
    Solution s;
    vector<int> nums1 = {1, 1, 1};
    assert(s.subarraySum(nums1, 2) == 2);
    vector<int> nums2 = {1, 2, 3};
    assert(s.subarraySum(nums2, 3) == 2);
    return 0;
}
