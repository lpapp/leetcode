#include <algorithm>
#include <cassert>
#include <vector>

using namespace std;

class Solution {
public:
    int nextBeautifulNumber(int n) {
        static const vector<int> balanced = [] {
            vector<int> res;
            for (int mask = 1; mask < 128; ++mask) {
                int total = 0;
                string s;
                for (int d = 1; d < 8; ++d) if (mask >> (d - 1) & 1) { total += d; s += string(d, '0' + d); }
                if (total > 7) continue;
                do res.push_back(stoi(s)); while (ranges::next_permutation(s).found);
            }
            ranges::sort(res);
            return res;
        }();
        return *ranges::upper_bound(balanced, n);
    }
};

int main()
{
    Solution s;
    assert(s.nextBeautifulNumber(1) == 22);
    assert(s.nextBeautifulNumber(1000) == 1333);
    assert(s.nextBeautifulNumber(3000) == 3133);
    return 0;
}
