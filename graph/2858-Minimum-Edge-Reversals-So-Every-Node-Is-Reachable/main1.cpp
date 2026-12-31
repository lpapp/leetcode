#include <cassert>
#include <vector>

using namespace std;

class Solution {
public:
    vector<int> minEdgeReversals(int n, vector<vector<int>>& edges) {
        vector<int> start(n + 1), adj(2 * edges.size());
        for (const vector<int>& edge : edges) { ++start[edge[0] + 1]; ++start[edge[1] + 1]; }
        for (int i = 0; i < n; ++i) start[i + 1] += start[i];
        vector<int> pos(start.cbegin(), start.cend() - 1);
        for (const vector<int>& edge : edges) { adj[pos[edge[0]]++] = edge[1] << 1 | 1; adj[pos[edge[1]]++] = edge[0] << 1; }
        vector<int> res(n), parent(n, -1), order{0};
        order.reserve(n);
        int reversals = 0;
        for (int i = 0; i < n; ++i) {
            const int u = order[i];
            for (int j = start[u]; j < start[u + 1]; ++j) {
                const int v = adj[j] >> 1;
                if (v == parent[u]) continue;
                parent[v] = u;
                res[v] = adj[j] & 1 ? 1 : -1;
                reversals += adj[j] & 1 ? 0 : 1;
                order.push_back(v);
            }
        }
        res[0] = reversals;
        for (int i = 1; i < n; ++i) res[order[i]] += res[parent[order[i]]];
        return res;
    }
};

int main()
{
    Solution s;
    vector<vector<int>> edges1 = {{2, 0}, {2, 1}, {1, 3}};
    vector<int> res1 = {1, 1, 0, 2};
    assert(s.minEdgeReversals(4, edges1) == res1);
    vector<vector<int>> edges2 = {{1, 2}, {2, 0}, {2, 1}};
    vector<int> res2 = {2, 0, 1};
    assert(s.minEdgeReversals(3, edges2) == res2);
    return 0;
}
