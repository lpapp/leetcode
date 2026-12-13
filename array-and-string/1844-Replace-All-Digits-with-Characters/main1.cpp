#include <cassert>
#include <string>

using namespace std;

class Solution {
public:
    string replaceDigits(string s) {
        for (size_t i = 1; i < s.size(); i += 2) s[i] = s[i - 1] + (s[i] - '0');
        return s;
    }
};

int main()
{
    Solution s;
    assert(s.replaceDigits("a1c1e1") == "abcdef");
    assert(s.replaceDigits("a1b2c3d4e") == "abbdcfdhe");
    return 0;
}
