#include <cassert>

class Solution {
public:
    int flipLights(int n, int presses) {
        if (!presses) return 1;
        if (n == 1) return 2;
        if (n == 2) return presses == 1 ? 3 : 4;
        return presses == 1 ? 4 : presses == 2 ? 7 : 8;
    }
};

int main()
{
    Solution s;
    assert(s.flipLights(1, 1) == 2);
    assert(s.flipLights(2, 1) == 3);
    assert(s.flipLights(3, 1) == 4);
    return 0;
}
