#include <cassert>
#include <string>

using namespace std;

class Solution {
public:
    int secondHighest(string s) {
        int second = -1;
        for (int highest = -1; const char c : s) if (isdigit(c)) {
            const int digit = c - '0';
            if (digit > highest) { second = highest; highest = digit; }
            else if (second < digit && digit < highest) second = digit;
        }
        return second;
    }
};

int main()
{
    Solution s;
    assert(s.secondHighest("dfa12321afd") == 2);
    assert(s.secondHighest("abc1111") == -1);
    return 0;
}
