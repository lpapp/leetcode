#include <algorithm>
#include <cassert>
#include <vector>

using namespace std;

class Solution {
public:
    string kthDistinct(vector<string>& arr, int k) {
        const int n = arr.size();
        vector<int> code(n);
        for (int i = 0; i < n; ++i) for (const char c : arr[i]) code[i] = code[i] * 27 + c - 'a' + 1;
        vector<int> sorted(code);
        ranges::sort(sorted);
        vector<int> once;
        for (int i = 0; i < n; ++i) if ((!i || sorted[i] != sorted[i - 1]) && (i + 1 == n || sorted[i] != sorted[i + 1])) once.push_back(sorted[i]);
        for (int i = 0; i < n; ++i) if (ranges::binary_search(once, code[i]) && !--k) return arr[i];
        return {};
    }
};

int main()
{
    Solution s;
    vector<string> arr1 = {"d", "b", "c", "b", "c", "a"};
    assert(s.kthDistinct(arr1, 2) == "a");
    vector<string> arr2 = {"aaa", "aa", "a"};
    assert(s.kthDistinct(arr2, 1) == "aaa");
    return 0;
}
