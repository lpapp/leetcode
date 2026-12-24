#include <cassert>
#include <string>
#include <vector>

using namespace std;

class Solution {
public:
    string longestPalindrome(string s) {
        const size_t sLength = s.size();
        vector<vector<bool>> dp(sLength, vector<bool>(sLength, true));
        size_t startIndex = 0, maxLength = 1;
        for (int i = sLength - 2; i >= 0; --i) {
            for (size_t j = i + 1; j < sLength; ++j) {
                dp[i][j] = false;
                if (s[i] == s[j]) {
                    dp[i][j] = dp[i + 1][j - 1];
                    if (dp[i][j] && maxLength < j - i + 1) {
                        maxLength = j - i + 1;
                        startIndex = i;
                    }
                }
            }
        }
      
        return s.substr(startIndex, maxLength);   
    }
};

int main()
{
    Solution s;
    assert(s.longestPalindrome("babad") == "bab");
    assert(s.longestPalindrome("cbbd") == "bb");
    return 0;
}
