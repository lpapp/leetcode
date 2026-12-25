#include <algorithm>
#include <cassert>
#include <string>
#include <unordered_map>
#include <vector>

using namespace std;

class Solution {
public:
    vector<vector<string>> groupAnagrams(vector<string>& strs) {
        unordered_map<string, int> index;
        vector<vector<string>> res;
        for (const string& str : strs) {
            string key(26, 0);
            for (const char c : str) ++key[c - 'a'];
            const auto [it, inserted] = index.try_emplace(key, res.size());
            if (inserted) res.emplace_back();
            res[it->second].push_back(str);
        }
        return res;
    }
};

int main()
{
    Solution s;
    vector<string> strs1 = {"eat", "tea", "tan", "ate", "nat", "bat"};
    vector<vector<string>> res1 = {{"bat"}, {"nat", "tan"}, {"ate", "eat", "tea"}};
    assert(s.groupAnagrams(strs1) == res1);
    vector<string> strs2 = {""};
    vector<vector<string>> res2 = {{""}};
    assert(s.groupAnagrams(strs2) == res2);
    vector<string> strs3 = {"a"};
    vector<vector<string>> res3 = {{"a"}};
    assert(s.groupAnagrams(strs3) == res3);
    return 0;
}
