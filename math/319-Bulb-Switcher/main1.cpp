#include <cassert>
#include <cmath>

class Solution {
public:
    int bulbSwitch(int n) {
        return sqrt(n);
    }
};

int main()
{
    Solution s;
    assert(s.bulbSwitch(0) == 0);
    assert(s.bulbSwitch(1) == 1);
    return 0;
}
