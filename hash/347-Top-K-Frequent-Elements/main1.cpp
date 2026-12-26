#include <algorithm>
#include <cassert>
#include <vector>

using namespace std;

class Solution {
public:
    vector<int> topKFrequent(vector<int>& nums, int k) {
        int cnt[20001] = {};
        for (const int num : nums) ++cnt[num + 10000];
        vector<int> res;
        for (int i = 0; i <= 20000; ++i) if (cnt[i]) res.push_back(i - 10000);
        nth_element(res.begin(), res.begin() + k - 1, res.end(), [&](const int a, const int b) { return cnt[a + 10000] > cnt[b + 10000]; });
        res.resize(k);
        return res;
    }
};

int main()
{
    Solution s;
    vector<int> nums1 = {1, 1, 1, 2, 2, 3};
    vector<int> res1 = {1, 2};
    assert(s.topKFrequent(nums1, 2) == res1);
    vector<int> nums2 = {1};
    vector<int> res2 = {1};
    assert(s.topKFrequent(nums2, 1) == res2);
    vector<int> nums3 = {1, 2, 1, 2, 1, 2, 3, 1, 3, 2};
    vector<int> res3 = {1, 2};
    assert(s.topKFrequent(nums3, 2) == res3);
    return 0;
}
