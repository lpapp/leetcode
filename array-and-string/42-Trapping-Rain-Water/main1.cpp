#include <algorithm>
#include <cassert>
#include <vector>

using namespace std;

class Solution {
public:
    int trap(vector<int>& height) {
        int res = 0;
        for (int l = 0, r = height.size() - 1, lMax = 0, rMax = 0; l < r; ) {
            if (height[l] < height[r]) { lMax = max(lMax, height[l]); res += lMax - height[l++]; }
            else { rMax = max(rMax, height[r]); res += rMax - height[r--]; }
        }
        return res;
    }
};

int main()
{
    Solution s;
    vector<int> height1 = {0, 1, 0, 2, 1, 0, 1, 3, 2, 1, 2, 1};
    assert(s.trap(height1) == 6);
    vector<int> height2 = {4, 2, 0, 3, 2, 5};
    assert(s.trap(height2) == 9);
    return 0;
}
