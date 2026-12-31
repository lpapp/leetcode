#include <algorithm>
#include <cassert>
#include <vector>

using namespace std;

class Solution {
public:
    vector<int> rearrangeArray(vector<int>& nums) {
        vector<int> res(nums.size());
        for (int positiveIndex = 0, negativeIndex = 1; const int currentNum : nums) {
            if (currentNum > 0) { res[positiveIndex] = currentNum; positiveIndex += 2; }    
            else { res[negativeIndex] = currentNum; negativeIndex += 2; }
        }
        return res;
    }
};

int main()
{
    Solution s;
    vector<int> nums1 = {3, 1, -2, -5, 2, -4};
    vector<int> res1 = {3, -2, 1, -5, 2, -4};
    assert(s.rearrangeArray(nums1) == res1);
    vector<int> nums2 = {-1, 1};
    vector<int> res2 = {1, -1};
    assert(s.rearrangeArray(nums2) == res2);
    return 0;
}
