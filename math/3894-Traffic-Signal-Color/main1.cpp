#include <cassert>
#include <string>

using namespace std;

class Solution {
public:
    string trafficSignal(int timer) {
        return !timer ? "Green" : timer == 30 ? "Orange" : timer > 30 && timer <= 90 ? "Red" : "Invalid";
    }
};

int main()
{
    Solution s;
    assert(s.trafficSignal(60) == "Red");
    assert(s.trafficSignal(5) == "Invalid");
    return 0;
}
