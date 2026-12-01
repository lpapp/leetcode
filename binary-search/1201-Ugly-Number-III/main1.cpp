#include <algorithm>
#include <cassert>
#include <numeric>

using namespace std;

class Solution {
public:
    int nthUglyNumber(int n, int a, int b, int c) {
        const long long ab = lcm<long long>(a, b), bc = lcm<long long>(b, c), ac = lcm<long long>(a, c), abc = lcm(ab, (long long)c);
        const auto count = [&](long long x) { return x / a + x / b + x / c - x / ab - x / bc - x / ac + x / abc; };
        for (long long low = 1, high = (long long)n * min({a, b, c}); ; ) {
            const long long mid = low + (high - low) / 2;
            if (count(mid) >= n) high = mid;
            else low = mid + 1;
            if (low == high) return low;
        }
    }
};

int main()
{
    Solution s;
    assert(s.nthUglyNumber(3, 2, 3, 5) == 4);
    assert(s.nthUglyNumber(4, 2, 3, 4) == 6);
    assert(s.nthUglyNumber(5, 2, 11, 13) == 10);
    assert(s.nthUglyNumber(1000000000, 2, 217983653, 336916467) == 1999999984);
    return 0;
}
