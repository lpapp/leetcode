#include <cassert>
#include <string>
#include <vector>

using namespace std;

class Solution {
public:
    int numWays(int steps, int arrLen) {
        const int m = min(arrLen, steps / 2 + 1);
        vector<int> dp(m);
        dp[0] = 1;
        for (int s = 1; s <= steps; ++s) for (int j = 0, left = 0; j < m; ++j) {
            const int old = dp[j];
            dp[j] = ((long long)left + old + (j + 1 < m ? dp[j + 1] : 0)) % 1000000007;
            left = old;
        }
        return dp[0];   
    }
};

int main()
{
    Solution s;
    assert(s.numWays(3, 2) == 4);
    assert(s.numWays(2, 4) == 2);
    assert(s.numWays(4, 2) == 8);
    return 0;
}
