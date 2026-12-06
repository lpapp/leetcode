#include <algorithm>
#include <cassert>
#include <vector>

using namespace std;

class Solution {
public:
    vector<vector<int>> validArrangement(vector<vector<int>>& pairs) {
        const int n = pairs.size();
        vector<int> vals;
        vals.reserve(2 * n);
        for (const vector<int>& p : pairs) vals.push_back(p[0]), vals.push_back(p[1]);
        ranges::sort(vals);
        vals.erase(ranges::unique(vals).begin(), vals.end());
        const int m = vals.size();
        const auto id = [&](const int x) { return int(ranges::lower_bound(vals, x) - vals.begin()); };
        vector<int> from(n), to(n), head(m + 1), balance(m);
        for (int i = 0; i < n; ++i) {
            from[i] = id(pairs[i][0]);
            to[i] = id(pairs[i][1]);
            ++head[from[i] + 1];
            ++balance[from[i]];
            --balance[to[i]];
        }
        for (int i = 0; i < m; ++i) head[i + 1] += head[i];
        vector<int> adj(n), slot(head.begin(), head.end() - 1);
        for (int i = 0; i < n; ++i) adj[slot[from[i]]++] = to[i];
        vector<int> next(head.begin(), head.end() - 1);
        int start = from[0];
        for (int i = 0; i < m; ++i) if (balance[i] == 1) start = i;
        vector<int> stack{start}, path;
        path.reserve(n + 1);
        while (!stack.empty()) {
            const int u = stack.back();
            if (next[u] < head[u + 1]) stack.push_back(adj[next[u]++]);
            else path.push_back(u), stack.pop_back();
        }
        vector<vector<int>> ans(n);
        for (int i = 0; i < n; ++i) ans[i] = {vals[path[n - i]], vals[path[n - i - 1]]};
        return ans;
    }
};

int main()
{
    Solution s;
    vector<vector<int>> pairs1 = {{5, 1}, {4, 5}, {11, 9}, {9, 4}};
    vector<vector<int>> res1 = {{11, 9}, {9, 4}, {4, 5}, {5, 1}};
    assert(s.validArrangement(pairs1) == res1);
    vector<vector<int>> pairs2 = {{1, 3}, {3, 2}, {2, 1}};
    vector<vector<int>> res2 = {{1, 3}, {3, 2}, {2, 1}};
    assert(s.validArrangement(pairs2) == res2);
    vector<vector<int>> pairs3 = {{1, 2}, {1, 3}, {2, 1}};
    vector<vector<int>> res3 = {{1, 2}, {2, 1}, {1, 3}};
    assert(s.validArrangement(pairs3) == res3);
    return 0;
}
