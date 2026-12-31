#include <algorithm>
#include <cassert>
#include <numeric>
#include <vector>

using namespace std;

class Solution {
public:
    bool gcdSort(vector<int>& nums) {
        const int mx = ranges::max(nums);
        vector<int> spf(mx + 1), root(mx + 1);
        iota(root.begin(), root.end(), 0);
        for (int i = 2; i <= mx; ++i) if (!spf[i]) for (int j = i; j <= mx; j += i) if (!spf[j]) spf[j] = i;
        const auto find = [&](int x) { while (root[x] != x) x = root[x] = root[root[x]]; return x; };
        for (const int num : nums) for (int x = num; x > 1; ) { const int p = spf[x]; root[find(num)] = find(p); while (x % p == 0) x /= p; }
        vector<int> sorted(nums);
        ranges::sort(sorted);
        for (int i = 0, n = nums.size(); i < n; ++i) if (nums[i] != sorted[i] && find(nums[i]) != find(sorted[i])) return false;
        return true;   
    }
};

int main()
{
    Solution s;
    vector<int> nums1 = {7, 21, 3};
    assert(s.gcdSort(nums1));
    vector<int> nums2 = {5, 2, 6, 2};
    assert(!s.gcdSort(nums2));
    vector<int> nums3 = {10, 5, 9, 3, 15};
    assert(s.gcdSort(nums3));
    return 0;
}
