class Solution {
/*
private:
    int countUpDown(vector<vector<int>>& grid, bool isInv) {
        int rows = grid.size(), cols = grid[0].size();
        int start = isInv ? 0 : rows - 1;
        int end = isInv ? rows : -1;
        int step = isInv ? 1 : -1;

        vector<int> cur(cols, 0), pre(cols, 0);
        int res = 0;

        for (int r = start; r != end; r += step) {
            for (int c = 0; c < cols; c++) {
                if (grid[r][c] == 0) {
                    cur[c] = 0;
                } else if (c == 0 || c == cols - 1) {
                    cur[c] = 1; // Edge: can't extend beyond grid
                } else {
                    // Extend the smallest of the three pyramids above/below
                    cur[c] = min({pre[c - 1], pre[c], pre[c + 1]}) + 1;
                }

                // If cur[c] = h, we can form pyramids of heights 2..h
                if (cur[c] > 1)
                    res += cur[c] - 1;
            }
            swap(cur, pre); // Move current row to pre for next iteration
        }
        return res;
    }

public:
    int countPyramids(vector<vector<int>>& grid) {
        // Count upright △ (bottom-up) and inverted ▽ (top-down)
        return countUpDown(grid, false) + countUpDown(grid, true);
    }
*/

private:
    int countPyr(vector<vector<int>>grid){
        int m = grid.size(), n = grid[0].size(), res = 0;

        for(int r=1; r<m; r++){
            for(int c=1; c<n-1; c++){
                if(grid[r][c] && grid[r-1][c]){
                    grid[r][c] = min(grid[r-1][c-1], grid[r-1][c+1]) +1;
                    res += grid[r][c] - 1;
                }
            }
        }
        return res;
    }

public:
    int countPyramids(vector<vector<int>>& grid) {
        int ans = countPyr(grid);

        reverse(begin(grid), end(grid));

        ans += countPyr(grid);

        return ans;
    }
};