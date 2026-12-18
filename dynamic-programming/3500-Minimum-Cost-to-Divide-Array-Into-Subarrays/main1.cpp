#include <cassert>
#include <vector>

using namespace std;

class Solution {
public:
    long long minimumCost(vector<int>& nums, vector<int>& cost, int k) {
        const int size = nums.size();
        vector<long long> numsPrefix(size + 1), costPrefix(size + 1), minCost(size + 1, LLONG_MAX);
        for (int i = 0; i < size; ++i) { numsPrefix[i + 1] = numsPrefix[i] + nums[i]; costPrefix[i + 1] = costPrefix[i] + cost[i]; }
        minCost[size] = 0;
        for (int start = size - 1; start >= 0; --start) for (int end = start + 1; end <= size; ++end) minCost[start] = min(minCost[start], minCost[end] + numsPrefix[end] * (costPrefix[end] - costPrefix[start]) + (long long)k * (costPrefix[size] - costPrefix[start]));
        return minCost[0];
    }
};

int main()
{
    Solution s;
    vector<int> nums1 = {3, 1, 4};
    vector<int> cost1 = {4, 6, 6};
    assert(s.minimumCost(nums1, cost1, 1) == 110);
    vector<int> nums2 = {4, 8, 5, 1, 14, 2, 2, 12, 1};
    vector<int> cost2 = {7, 2, 8, 4, 2, 2, 1, 1, 2};
    assert(s.minimumCost(nums2, cost2, 7) == 985);
    return 0;
}
