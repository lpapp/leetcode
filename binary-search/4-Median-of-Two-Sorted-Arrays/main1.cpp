#include <algorithm>
#include <cassert>
#include <limits>
#include <vector>

using namespace std;

class Solution {
public:
    double findMedianSortedArrays(vector<int>& nums1, vector<int>& nums2) {
        if (nums1.size() > nums2.size()) return findMedianSortedArrays(nums2, nums1);
        const int m = nums1.size(), n = nums2.size();
        for (int lo = 0, hi = m; lo <= hi; ) {
            const int i = (lo + hi) / 2, j = (m + n + 1) / 2 - i;
            const int l1 = i ? nums1[i - 1] : INT_MIN, r1 = i < m ? nums1[i] : INT_MAX, l2 = j ? nums2[j - 1] : INT_MIN, r2 = j < n ? nums2[j] : INT_MAX;
            if (l1 > r2) hi = i - 1;
            else if (l2 > r1) lo = i + 1;
            else return (m + n) & 1 ? max(l1, l2) : (max(l1, l2) + min(r1, r2)) / 2.0;
        }
        return 0;
    }
};


int main()
{
    Solution s;
    vector<int> nums11 = {1, 3};
    vector<int> nums12 = {2};
    assert(s.findMedianSortedArrays(nums11, nums12) == 2.00000);
    vector<int> nums21 = {1, 2};
    vector<int> nums22 = {3, 4};
    assert(s.findMedianSortedArrays(nums21, nums22) == 2.50000);
    return 0;
}
