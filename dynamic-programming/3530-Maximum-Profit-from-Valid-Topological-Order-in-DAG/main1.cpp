#include <bit>
#include <cassert>
#include <vector>

using namespace std;

class Solution {
public:
    int maxProfit(int n, vector<vector<int>>& edges, vector<int>& score) {
        vector<int> pre(n);
        for (const vector<int>& edge : edges) pre[edge[1]] |= 1 << edge[0];
        vector<int> dp(1 << n, -1);
        dp[0] = 0;
        for (int mask = 0; mask < (1 << n); ++mask) {
            if (dp[mask] < 0) continue;
            const int pos = popcount(static_cast<unsigned>(mask)) + 1;
            for (int v = 0; v < n; ++v) if (!(mask >> v & 1) && (pre[v] & mask) == pre[v]) dp[mask | 1 << v] = max(dp[mask | 1 << v], dp[mask] + score[v] * pos);
        }
        return dp.back();   
    }
};

int main()
{
    Solution s;
    vector<vector<int>> edges1 = {{0, 1}};
    vector<int> score1 = {2, 3};
    assert(s.maxProfit(2, edges1, score1) == 8);
    vector<vector<int>> edges2 = {{0, 1}, {0, 2}};
    vector<int> score2 = {1, 6, 3};
    assert(s.maxProfit(3, edges2, score2) == 25);
    return 0;
}
