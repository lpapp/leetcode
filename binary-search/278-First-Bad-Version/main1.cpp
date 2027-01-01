#include <cassert>

bool isBadVersion(int version) { return version; }

class Solution {
public:
    int firstBadVersion(int n) {
        int lo = 1;
        for (int hi = n; lo < hi;) {
            const int mid = lo + (hi - lo) / 2;
            if (isBadVersion(mid)) hi = mid;
            else lo = mid + 1;
        }
        return lo;
    }
};

int main()
{
    Solution s;
    assert(s.firstBadVersion(5) == 4);
    assert(s.firstBadVersion(1) == 1);
    return 0;
}
