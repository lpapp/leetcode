#include <cassert>
#include <vector>

using namespace std;

class Solution {
    static bool isConsecutive(const char a, const char b) {
        const int diff = abs(a - b);
        return diff == 1 || diff == 25;
    }
public:
    string resultingString(string s) {
        int top = 0;
        for (const char c : s) {
            if (top > 0 && isConsecutive(s[top - 1], c)) --top;
            else s[top++] = c;
        }
        s.resize(top);
        return s;   
    }
};

int main()
{
    Solution s;
    assert(s.resultingString("abc") == "c");
    assert(s.resultingString("adcb") == "");
    assert(s.resultingString("zadb") == "db");
    return 0;
}
