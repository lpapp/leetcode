#include <cassert>
#include <string>
#include <vector>

using namespace std;

class Solution {
public:
    string longestPalindrome(string s) {
        int b = 0, len = 1;
        for (int c = 0, n = s.size(); c < n; ++c) for (int odd = 0; odd < 2; ++odd) { int l = c, r = c + odd; while (l >= 0 && r < n && s[l] == s[r]) { --l; ++r; } if (r - l - 1 > len) { len = r - l - 1; b = l + 1; } }
        return s.substr(b, len);
    }
};

int main()
{
    Solution s;
    assert(s.longestPalindrome("babad") == "bab");
    assert(s.longestPalindrome("cbbd") == "bb");
    return 0;
}
