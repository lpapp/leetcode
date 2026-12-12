#include <cassert>
#include <vector>

using namespace std;

class Solution {
public:
    long long maxProduct(vector<int>& nums) {
        int min1 = INT_MAX, min2 = INT_MAX, max1 = INT_MIN, max2 = INT_MIN;
        for (const int num : nums) {
            if (num < min1) { min2 = min1; min1 = num; } else if (num < min2) min2 = num;
            if (num > max1) { max2 = max1; max1 = num; } else if (num > max2) max2 = num;
        }
        constexpr long long LIMIT = 100'000;
        const long long smallPair = static_cast<long long>(min1) * min2, largePair = static_cast<long long>(max1) * max2, crossPair = static_cast<long long>(min1) * max1;
        return max({smallPair * LIMIT, largePair * LIMIT, -crossPair * LIMIT});
    }
};

int main()
{
    Solution s;
    vector<int> nums1 = {-5, 7, 0};
    assert(s.maxProduct(nums1) == 3500000);
    vector<int> nums2 = {-4, -2, -1, -3};
    assert(s.maxProduct(nums2) == 1200000);
    vector<int> nums3 = {0, 10, 0};
    assert(s.maxProduct(nums3) == 0);
    return 0;
}
