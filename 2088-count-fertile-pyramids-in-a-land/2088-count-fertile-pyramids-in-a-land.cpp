class Solution {
private:
    int countUpDown(vector<vector<int>>& grid, bool isInv) {
        int rows = grid.size(), cols = grid[0].size();

        int start = isInv ? 0 : rows - 1;
        int end = isInv ? rows : -1;
        int step = isInv ? 1 : -1;

        vector<int> cur(cols, 0);
        vector<int> pre(cols, 0);

        int res = 0;

        for (int r = start; r != end; r += step) {
            for (int c = 0; c < cols; c++) {
                if (grid[r][c] == 0) {
                    cur[c] = 0;
                } else if (c == 0 || c == cols - 1) {
                    cur[c] = 1;
                } else {
                    cur[c] = min({pre[c - 1], pre[c], pre[c + 1]}) + 1;
                }

                if (cur[c] > 1) {
                    res += cur[c] - 1;
                }
            }
            swap(cur, pre);
        }
        return res;
    }

public:
    int countPyramids(vector<vector<int>>& grid) {
        return countUpDown(grid, false) + countUpDown(grid, true);
    }
};
