#include <cassert>
#include <string>

using namespace std;

class Solution {
public:
    int firstMatchingIndex(string s) {
        const int n = s.size();
        for (int i = 0; i < n / 2; ++i) if (s[i] == s[n - i - 1]) return i;
        return n & 1 ? n / 2 : -1;
    }
};

int main()
{
    Solution s;
    assert(s.firstMatchingIndex("abcacbd") == 1);
    assert(s.firstMatchingIndex("abc") == 1);
    assert(s.firstMatchingIndex("abcdab") == -1);
    return 0;
}
