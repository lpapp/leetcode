#include <cassert>
#include <queue>
#include <vector>

using namespace std;

class Solution {
    static vector<int> topologicalSort(const vector<vector<int>>& graph, vector<int> indegree) {
        const int count = graph.size();
        vector<int> res;
        queue<int> ready;
        for (int node = 0; node < count; ++node) if (indegree[node] == 0) ready.push(node);
        while (!ready.empty()) {
            const int node = ready.front();
            ready.pop();
            res.push_back(node);
            for (const int next : graph[node]) if (--indegree[next] == 0) ready.push(next);
        }
        return res;
    }
public:
    vector<int> sortItems(int n, int m, vector<int>& group, vector<vector<int>>& beforeItems) {
        int groupCount = m;
        vector<int> groupOf(group);
        for (int item = 0; item < n; ++item) if (groupOf[item] == -1) groupOf[item] = groupCount++;
        vector<vector<int>> itemGraph(n), groupGraph(groupCount);
        vector<int> itemIndegree(n), groupIndegree(groupCount);
        for (int item = 0; item < n; ++item) {
            for (const int before : beforeItems[item]) {
                itemGraph[before].push_back(item);
                ++itemIndegree[item];
                if (groupOf[before] != groupOf[item]) {
                    groupGraph[groupOf[before]].push_back(groupOf[item]);
                    ++groupIndegree[groupOf[item]];
                }
            }
        }
        const vector<int> itemOrder = topologicalSort(itemGraph, itemIndegree);
        if (static_cast<int>(itemOrder.size()) != n) return {};
        const vector<int> groupOrder = topologicalSort(groupGraph, groupIndegree);
        if (static_cast<int>(groupOrder.size()) != groupCount) return {};
        vector<vector<int>> groupItems(groupCount);
        for (const int item : itemOrder) groupItems[groupOf[item]].push_back(item);
        vector<int> res;
        for (const int currentGroup : groupOrder) res.insert(res.end(), groupItems[currentGroup].begin(), groupItems[currentGroup].end());
        return res;
    }
};

int main()
{
    Solution s;
    vector<int> group1 = {-1, -1, 1, 0, 0, 1, 0, -1};
    vector<vector<int>> beforeItems1 = {{}, {6}, {5}, {6}, {3, 6}, {}, {}, {}};
    vector<int> res1 = {6, 3, 4, 1, 5, 2, 0, 7};
    assert(s.sortItems(8, 2, group1, beforeItems1) == res1);

    vector<int> group2 = {-1, -1, 1, 0, 0, 1, 0, -1};
    vector<vector<int>> beforeItems2 = {{}, {6}, {5}, {6}, {3}, {}, {4}, {}};
    vector<int> res2 = {};
    assert(s.sortItems(8, 2, group2, beforeItems2) == res2);
    return 0;
}
