#include <cassert>
#include <string>

using namespace std;

class Solution {
public:
    bool isValid(string s) {
        if (s.size() & 1) return false;
        int t = 0;
        for (const char c : s) if (c == '(') s[t++] = ')'; else if (c == '[') s[t++] = ']'; else if (c == '{') s[t++] = '}'; else if (!t || s[--t] != c) return false;
        return !t;
    }
};

int main()
{
    Solution s;
    assert(s.isValid("()"));
    assert(s.isValid("()[]{}"));
    assert(!s.isValid("(]"));
    assert(s.isValid("([])"));
    assert(!s.isValid("([)]"));
    return 0;
}
