#include <bitset>
#include <cassert>
#include <vector>

using namespace std;

class Solution {
public:
    bool matchReplacement(string s, string sub, vector<vector<char>>& mappings) {
        vector<bitset<5000>> pos(128), allowed(128);
        vector<vector<char>> to(128);
        for (int i = 0; i < (int)s.size(); ++i) pos[s[i]][i] = true;
        for (const vector<char>& m : mappings) to[m[0]].push_back(m[1]);
        for (const char c : sub) if (allowed[c].none()) {
            allowed[c] = pos[c];
            for (const char x : to[c]) allowed[c] |= pos[x];
        }
        bitset<5000> res; res.set();
        for (int j = 0; j < (int)sub.size(); ++j) res &= allowed[sub[j]] >> j;
        return res.any();
    }
};

int main()
{
    Solution s;
    vector<vector<char>> mappings1 = {{'e', '3'}, {'t', '7'}, {'t', '8'}};
    assert(s.matchReplacement("fool3e7bar", "leet", mappings1));
    vector<vector<char>> mappings2 = {{'o', '0'}};
    assert(!s.matchReplacement("fooleetbar", "f00l", mappings2));
    vector<vector<char>> mappings3 = {{'e', '3'}, {'t', '7'}, {'t', '8'}, {'d', 'b'}, {'p', 'b'}};
    assert(s.matchReplacement("Fool33tbaR", "leetd", mappings3));
    return 0;
}
