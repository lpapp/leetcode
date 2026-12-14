#include <cassert>
#include <vector>

using namespace std;

class Solution {
    static int countPyramids(const vector<vector<int>>& grid, const bool inverse) {
        int rows = grid.size(), columns = grid[0].size(), res = 0;
        vector<int> previous(columns), current(columns);
        for (int step = 0; step < rows; ++step) {
            const int row = inverse ? step : rows - 1 - step;
            for (int column = 0; column < columns; ++column) {
                if (!grid[row][column]) current[column] = -1;
                else if (!step || !column || column == columns - 1) current[column] = 0;
                else res += current[column] = min({previous[column - 1], previous[column], previous[column + 1]}) + 1;
            }
            current.swap(previous);
        }
        return res;
    }
public:
    int countPyramids(vector<vector<int>>& grid) {
        return countPyramids(grid, false) + countPyramids(grid, true);
    }
};

int main()
{
    Solution s;
    vector<vector<int>> grid1 = {{0, 1, 1, 0}, {1, 1, 1, 1}};
    assert(s.countPyramids(grid1) == 2);
    vector<vector<int>> grid2 = {{1, 1, 1}, {1, 1, 1}};
    assert(s.countPyramids(grid2) == 2);
    vector<vector<int>> grid3 = {{1, 1, 1, }, {1, 1, 1}};
    assert(s.countPyramids(grid3) == 13);
    return 0;
}
