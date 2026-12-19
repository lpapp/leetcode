#include <algorithm>
#include <cassert>
#include <vector>

using namespace std;

class Solution {
public:
    bool isPrefixString(string s, vector<string>& words) {
        for (int n = s.size(), pos = 0; const string& word : words) {
            int len = word.size();
            if (pos + len > n || s.compare(pos, len, word)) return false;
            pos += len;
            if (pos == n) return true;
        }
        return false;
    }
};

int main()
{
    Solution s;
    vector<string> words1 = {"i", "love", "leetcode", "apples"};
    assert(s.isPrefixString("iloveleetcode", words1));
    vector<string> words2 = {"apples", "i", "love", "leetcode"};
    assert(!s.isPrefixString("iloveleetcode", words2));
    return 0;
}
