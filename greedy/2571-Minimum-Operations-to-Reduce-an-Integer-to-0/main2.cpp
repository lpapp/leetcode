#include <cassert>

class Solution {
public:
    int minOperations(int n) {
        int res = 0, ones = 0;
        for (; n; n >>= 1) if (n & 1) ++ones; else if (ones) { ++res; ones = ones > 1; }
        return res + (ones > 1 ? 2 : ones);
    }
};

int main()
{
    Solution s;
    assert(s.minOperations(39) == 3);
    assert(s.minOperations(54) == 3);
    return 0;
}
