#include <bitset>
#include <cassert>
#include <string>
#include <vector>

using namespace std;

class Solution {
    static constexpr int OFFSET = 1000;
    using Bits = bitset<2 * OFFSET>;
public:
    bool possiblyEquals(string s1, string s2) {
        const int n = s1.size(), m = s2.size();
        Bits neg, pos, zero;
        for (int k = 0; k < OFFSET; ++k) neg[k] = 1;
        for (int k = OFFSET + 1; k < 2 * OFFSET; ++k) pos[k] = 1;
        zero[OFFSET] = 1;
        vector<vector<Bits>> dp(n + 1, vector<Bits>(m + 1));
        dp[0][0] = zero;
        for (int i = 0; i <= n; ++i) {
            for (int j = 0; j <= m; ++j) {
                const Bits cur = dp[i][j];
                if (cur.none()) continue;
                const Bits le = cur & ~pos, ge = cur & ~neg;
                if (le.any())
                    for (int p = i, w = 0; p < min(i + 3, n) && isdigit(s1[p]); ++p) {
                        w = w * 10 + s1[p] - '0';
                        dp[p + 1][j] |= le << w;
                    }
                if (ge.any())
                    for (int p = j, w = 0; p < min(j + 3, m) && isdigit(s2[p]); ++p) {
                        w = w * 10 + s2[p] - '0';
                        dp[i][p + 1] |= ge >> w;
                    }
                if (i < n && !isdigit(s1[i])) dp[i + 1][j] |= (cur & neg) << 1;
                if (j < m && !isdigit(s2[j])) dp[i][j + 1] |= (cur & pos) >> 1;
                if (i < n && j < m && s1[i] == s2[j] && !isdigit(s1[i]))
                    dp[i + 1][j + 1] |= cur & zero;
            }
        }
        return dp[n][m][OFFSET];
    }
};

int main()
{
    Solution s;
    assert(s.possiblyEquals("internationalization", "i18n"));
    assert(s.possiblyEquals("l123e", "44"));
    assert(!s.possiblyEquals("a5b", "c5b"));
    return 0;
}
