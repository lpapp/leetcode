#include <bitset>
#include <cassert>
#include <vector>

using namespace std;

class Solution {
public:
    vector<int> toggleLightBulbs(vector<int>& bulbs) {
        bitset<101> on;
        for (const int bulb : bulbs) on.flip(bulb);
        vector<int> res;
        for (int i = 1; i <= 100; ++i) if (on[i]) res.push_back(i);
        return res;
    }
};

int main()
{
    Solution s;
    vector<int> bulbs1 = {10, 30, 20, 10};
    vector<int> res1 = {20, 30};
    assert(s.toggleLightBulbs(bulbs1) == res1);
    vector<int> bulbs2 = {100, 100};
    vector<int> res2 = {};
    assert(s.toggleLightBulbs(bulbs2) == res2);
    return 0;
}
