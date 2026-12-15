class Solution {
public:
    int m, n;
/*
    void dfs(vector<vector<int>>& land, int r, int c, int& minR, int& minC,
             int& maxR, int& maxC) {
        if (r < 0 || r >= m || c < 0 || c >= n || land[r][c] != 1)
            return;

        // Mark visited by converting farmland to forested land
        land[r][c] = 0;

        // Update bounding box
        minR = min(minR, r);
        minC = min(minC, c);
        maxR = max(maxR, r);
        maxC = max(maxC, c);

        // Explore all 4 directions
        dfs(land, r + 1, c, minR, minC, maxR, maxC);
        dfs(land, r - 1, c, minR, minC, maxR, maxC);
        dfs(land, r, c + 1, minR, minC, maxR, maxC);
        dfs(land, r, c - 1, minR, minC, maxR, maxC);
    }

    vector<vector<int>> findFarmland(vector<vector<int>>& land) {
        m = land.size();
        n = land[0].size();
        vector<vector<int>> result;

        for (int r = 0; r < m; r++) {
            for (int c = 0; c < n; c++) {
                if (land[r][c] == 1) {
                    int minR = r, minC = c, maxR = r, maxC = c;

                    dfs(land, r, c, minR, minC, maxR, maxC);

                    result.push_back({minR, minC, maxR, maxC});
                }
            }
        }
        return result;
    }
*/
    void bfs(vector<vector<int>>&land, int r, int c, int &maxR, int &maxC){
        vector<vector<int>>directions = {{0, 1}, {0, -1}, {1, 0}, {-1, 0}};

        queue<pair<int, int>>que;
        que.push({r, c});

        while(!que.empty()){
            auto cur = que.front();
            que.pop();

            maxR = max(maxR, cur.first);
            maxC = max(maxC, cur.second);

            for(auto &dir: directions){
                int newR = cur.first + dir[0];
                int newC = cur.second + dir[1];

                if(newR >= 0 && newR < m && newC >= 0 && newC < n && land[newR][newC] == 1){
                    land[newR][newC] = 0;
                    que.push({newR, newC}); 
                }
            }
        }
    }


    vector<vector<int>> findFarmland(vector<vector<int>>& land) {
        m = land.size();
        n = land[0].size();
        
        vector<vector<int>>result;

        for(int r=0; r<m; r++){
            for(int c=0; c<n; c++){
                if(land[r][c] == 1){
                    int minR = r, minC = c, maxR = r, maxC = c;
                    bfs(land, r, c, maxR, maxC);

                    result.push_back({minR, minC, maxR, maxC});
                }
            }
        }
        return result;
    }

    
};