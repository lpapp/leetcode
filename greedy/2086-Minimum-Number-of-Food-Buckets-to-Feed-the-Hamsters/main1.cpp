#include <cassert>
#include <string>

using namespace std;

class Solution {
public:
    int minimumBuckets(string hamsters) {
        int c = 0;
        for (int i = 0, n = hamsters.size(); i < n; ++i) if (hamsters[i] == 'H') { if (hamsters[i + 1] == '.') { ++c; i += 2; } else if (i && hamsters[i - 1] == '.') ++c; else return -1; }
        return c;   
    }
};

int main()
{
    Solution s;
    assert(s.minimumBuckets("H..H") == 2);
    assert(s.minimumBuckets(".H.H.") == 1);
    assert(s.minimumBuckets(".HHH.") == -1);
    return 0;
}
