#include <algorithm>
#include <cassert>
#include <numeric>
#include <utility>
#include <vector>

using namespace std;


class Solution {
    string go(const string& s, int l, int r) {
        vector<string> parts;
        for (int i = l, start = l, bal = 0; i < r; ++i) if (!(bal += s[i] == '1' ? 1 : -1)) { parts.push_back('1' + go(s, start + 1, i) + '0'); start = i + 1; }
        sort(parts.begin(), parts.end(), greater<string>());
        string res;
        for (const string& part : parts) res += part;
        return res;
    }
public:
    string makeLargestSpecial(string s) { return go(s, 0, s.size()); }
};

int main()
{
    Solution s;
    assert(s.makeLargestSpecial("11011000") == "11100100");
    assert(s.makeLargestSpecial("10") == "10");
    return 0;
}
