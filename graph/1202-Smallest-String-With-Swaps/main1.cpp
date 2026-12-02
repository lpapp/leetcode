#include <algorithm>
#include <cassert>
#include <numeric>
#include <vector>

using namespace std;

class Solution {
    static int find(vector<int>& parent, int x) { while (parent[x] != x) x = parent[x] = parent[parent[x]]; return x; }
public:
    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        const int n = s.size();
        vector<int> parent(n), head(n, -1), next(n), order(n), count(27, 0);
        iota(parent.begin(), parent.end(), 0);
        for (const vector<int>& pair : pairs) parent[find(parent, pair[0])] = find(parent, pair[1]);
        for (int i = n - 1; i >= 0; --i) { const int root = find(parent, i); next[i] = head[root]; head[root] = i; }
        for (const char c : s) ++count[c - 'a' + 1];
        for (int i = 0; i < 26; ++i) count[i + 1] += count[i];
        for (int i = 0; i < n; ++i) order[count[s[i] - 'a']++] = i;
        string res(n, ' ');
        for (const int index : order) { const int root = find(parent, index); res[head[root]] = s[index]; head[root] = next[head[root]]; }
        return res;
    }
};

int main()
{
    Solution s;
	vector<vector<int>> pairs1 = {
        {0, 3},
        {1, 2}
	};
	assert(s.smallestStringWithSwaps("dcab", pairs1) == "bacd");
	vector<vector<int>> pairs2 = {
        {0, 3},
        {1, 2},
        {0, 2}
	};
	assert(s.smallestStringWithSwaps("dcab", pairs2) == "abcd");
	vector<vector<int>> pairs3 = {
        {0, 1},
        {1, 2}
	};
	assert(s.smallestStringWithSwaps("cab", pairs3) == "abc");
    return 0;
}
