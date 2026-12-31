#include <cassert>
#include <vector>

using namespace std;

class Solution {
public:
    vector<int> maxSlidingWindow(vector<int>& nums, int k) {
        const int n = nums.size();
        vector<int> dq(n), res; res.reserve(n - k + 1);
        for (int i = 0, head = 0, tail = 0; i < n; ++i) {
            if (head < tail && dq[head] <= i - k) ++head;
            while (head < tail && nums[dq[tail - 1]] <= nums[i]) --tail;
            dq[tail++] = i;
            if (i >= k - 1) res.push_back(nums[dq[head]]);
        }
        return res;
    }
};

int main()
{
    Solution s;
    vector<int> nums1 = {1, 3, -1, -3, 5, 3, 6, 7};
    vector<int> res1 = {3, 3, 5, 5, 6, 7};
    assert(s.maxSlidingWindow(nums1, 3) == res1);
    vector<int> nums2 = {1};
    vector<int> res2 = {1};
    assert(s.maxSlidingWindow(nums2, 1) == res2);
    return 0;
}
