#include <cassert>
#include <string>

using namespace std;

class Solution {
public:
    int minDeletion(string s, int k) {
        int cnt[26] = {}, bucket[17] = {}, d = 0, res = 0;
        for (const char c : s) ++cnt[c - 'a'];
        for (const int v : cnt) if (v) { ++bucket[v]; ++d; }
        for (int f = 1; f <= 16 && d > k; ++f) { const int t = min(bucket[f], d - k); res += t * f; d -= t; }
        return res;
    }
};

int main()
{
    Solution s;
    assert(s.minDeletion("abc", 2) == 1);
    assert(s.minDeletion("aabb", 2) == 0);
    assert(s.minDeletion("yyyzz", 1) == 2);
    return 0;
}
