#include <cassert>
#include <string>

using namespace std;

class Solution {
public:
    long long appealSum(string s) {
        long long res = 0, cur = 0;
        for (int i = 1, n = s.size(), last[26]{}; i <= n; ++i) { int& pos = last[s[i - 1] - 'a']; cur += i - pos; res += cur; pos = i; }
        return res;   
    }
};

int main()
{
    Solution s;
    assert(s.appealSum("abbca") == 28);
    assert(s.appealSum("code") == 20);
    return 0;
}
