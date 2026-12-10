#include <cassert>
#include <vector>

using namespace std;

class Solution {
public:
    vector<int> arrayChange(vector<int>& nums, vector<vector<int>>& operations) {
        vector<int> indices(1'000'001);
        for (int i = 0, n = nums.size(); i < n; ++i) indices[nums[i]] = i;
        for (const vector<int>& operation : operations) {
            const int index = indices[operation[0]];
            nums[index] = operation[1];
            indices[operation[1]] = index;
        }
        return nums;
    }
};

int main()
{
    Solution s;
    vector<int> nums1 = {1, 2, 4, 6};
    vector<vector<int>> operations1 = {{1, 3}, {4, 7}, {6, 1}};
    vector<int> res1 = {3, 2, 7, 1};
    assert(s.arrayChange(nums1, operations1) == res1);
    vector<int> nums2 = {1, 2};
    vector<vector<int>> operations2 = {{1, 3}, {2, 1}, {3, 2}};
    vector<int> res2 = {2, 1};
    assert(s.arrayChange(nums2, operations2) == res2);
    return 0;
}
