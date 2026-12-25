#include <cassert>
#include <string>

using namespace std;

class Solution {
public:
    string minRemoveToMakeValid(string s) {
        int j = 0, open = 0, pairs = 0;
        for (const char c : s) { if (c == ')') { if (!open) continue; --open; ++pairs; } else if (c == '(') ++open; s[j++] = c; }
        int w = 0;
        for (int i = 0; i < j; ++i) { if (s[i] == '(') { if (!pairs) continue; --pairs; } s[w++] = s[i]; }
        s.resize(w);
        return s;   
    }
};

int main()
{
    Solution s;
    assert(s.minRemoveToMakeValid("lee(t(c)o)de)") == "lee(t(c)o)de");
    assert(s.minRemoveToMakeValid("a)b(c)d") == "ab(c)d");
    assert(s.minRemoveToMakeValid("))((") == "");
    return 0;
}
