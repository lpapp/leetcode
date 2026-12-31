#include <algorithm>
#include <cassert>
#include <numeric>
#include <queue>
#include <unordered_map>
#include <vector>

using namespace std;

class Solution {
public:
    int findCenter(vector<vector<int>>& edges) {
        return edges[0][0] == edges[1][0] || edges[0][0] == edges[1][1] ? edges[0][0] : edges[0][1];
    }
};

int main()
{
    Solution s;
    vector<vector<int>> edges1 = {{1, 2}, {2, 3}, {4, 2}};
    assert(s.findCenter(edges1) == 2);
    vector<vector<int>> edges2 = {{1, 2}, {5, 1}, {1, 3}, {1, 4}};
    assert(s.findCenter(edges2) == 1);
    return 0;
}
