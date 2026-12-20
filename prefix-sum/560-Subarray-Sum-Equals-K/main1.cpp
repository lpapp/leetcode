#include <cassert>
#include <unordered_map>
#include <vector>

using namespace std;

class Solution {
public:
    int subarraySum(vector<int>& nums, int k) {
        int n = nums.size(), sz = 1;
        while (sz < 2 * (n + 1)) sz <<= 1;
        const unsigned mask = sz - 1;
        vector<int> keys(sz), cnt(sz);
        vector<char> used(sz);
        int res = 0, sum = 0;
        auto slot = [&](int v) {
            unsigned i = (v * 2654435761u) >> 7 & mask;
            while (used[i] && keys[i] != v) i = (i + 1) & mask;
            return i;
        };
        used[0] = cnt[0] = 1;
        for (int x : nums) {
            sum += x;
            const unsigned i = slot(sum - k);
            if (used[i]) res += cnt[i];
            const unsigned j = slot(sum);
            used[j] = 1, keys[j] = sum, ++cnt[j];
        }
        return res;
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
