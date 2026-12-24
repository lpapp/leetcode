#include <bit>
#include <cassert>

using namespace std;

class Solution {
public:
    int minOperations(int n) {
        return popcount(static_cast<unsigned>(3 * n ^ n));   
    }
};

int main()
{
    Solution s;
    assert(s.minOperations(39) == 3);
    assert(s.minOperations(54) == 3);
    return 0;
}
