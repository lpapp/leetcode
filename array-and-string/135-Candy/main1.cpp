#include <algorithm>
#include <cassert>
#include <vector>

using namespace std;

class Solution {
public:
    int candy(vector<int>& ratings) {
        int res = 1;
        for (int i = 1, n = ratings.size(), up = 0, down = 0, peak = 0; i < n; ++i) {
            if (ratings[i] > ratings[i - 1]) { peak = ++up; down = 0; res += up + 1; }
            else if (ratings[i] == ratings[i - 1]) { peak = up = down = 0; ++res; }
            else { up = 0; ++down; res += down + (peak < down); }
        }
        return res;
    }
};

int main()
{
    Solution s;
    vector<int> ratings1 = {1, 0, 2};
    assert(s.candy(ratings1) == 5);
    vector<int> ratings2 = {1, 2, 2};
    assert(s.candy(ratings2) == 4);
    return 0;
}
