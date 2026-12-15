#include <cassert>
#include <vector>

using namespace std;

class Solution {
public:
    vector<vector<int>> findFarmland(vector<vector<int>>& land) {
        const int m = land.size(), n = land[0].size();
        vector<vector<int>> res;
        for (int r = 0; r < m; ++r)
            for (int c = 0; c < n; ++c) {
                if (!land[r][c] || (c && land[r][c - 1]) || (r && land[r - 1][c])) continue;
                int r2 = r, c2 = c;
                while (r2 + 1 < m && land[r2 + 1][c]) ++r2;
                while (c2 + 1 < n && land[r2][c2 + 1]) ++c2;
                res.push_back({r, c, r2, c2});
                c = c2;
            }
        return res;       
    }
};

int main()
{
    Solution s;
    vector<vector<int>> land1 = {{1, 0, 0}, {0, 1, 1}, {0, 1, 1}};
    vector<vector<int>> res1 = {{0, 0, 0, 0}, {1, 1, 2, 2}};
    assert(s.findFarmland(land1) == res1);
    vector<vector<int>> land2 = {{1, 1}, {1, 1}};
    vector<vector<int>> res2 = {{0, 0, 1, 1}};
    assert(s.findFarmland(land2) == res2);
    vector<vector<int>> land3 = {{0}};
    vector<vector<int>> res3 = {};
    assert(s.findFarmland(land3) == res3);
    return 0;
}
