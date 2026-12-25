#include <cassert>
#include <string>
#include <vector>

using namespace std;

class Solution {
public:
    int maximalRectangle(vector<vector<char>>& matrix) {
        const int n = matrix[0].size();
        vector<int> h(n), l(n), r(n, n);
        int res = 0;
        for (const vector<char>& row : matrix) {
            for (int j = 0, left = 0; j < n; ++j) if (row[j] == '1') { ++h[j]; l[j] = max(l[j], left); } else { h[j] = l[j] = 0; left = j + 1; }
            for (int j = n - 1, right = n; j >= 0; --j) if (row[j] == '1') r[j] = min(r[j], right); else { r[j] = n; right = j; }
            for (int j = 0; j < n; ++j) res = max(res, (r[j] - l[j]) * h[j]);
        }
        return res;      
    }
};

int main()
{
    Solution s;
    vector<vector<char>> matrix1 = {
        {'1', '0', '1', '0', '0'},
        {'1', '0', '1', '1', '1'},
        {'1', '1', '1', '1', '1'},
        {'1', '0', '0', '1', '0'}
    };
    assert(s.maximalRectangle(matrix1) == 6);
    vector<vector<char>> matrix2 = {{'0'}};
    assert(s.maximalRectangle(matrix2) == 0);
    vector<vector<char>> matrix3 = {{'1'}};
    assert(s.maximalRectangle(matrix3) == 1);
    return 0;
}
