class Solution {
    static vector<int> toposort(const vector<vector<int>>& before) {  
        int n = before.size();
        vector<vector<int>> after(n);  
        vector<int> need(n), ready;  
        
        for (int v = 0; v < n; ++v) {
            need[v] = before[v].size();
            for (int u : before[v])
                after[u].push_back(v);
            if (!need[v])
                ready.push_back(v);
        }
        
        // The list grows while we walk it (acts as a queue)
        for (int k = 0; k < (int)ready.size(); ++k)  
            for (int v : after[ready[k]])
                if (!--need[v])
                    ready.push_back(v);
                    
        // If not all nodes were processed, there is a cycle
        if ((int)ready.size() < n)
            ready.clear();  
        return ready;
    }

public:
    vector<int> sortItems(int n, int m, vector<int>& group, vector<vector<int>>& beforeItems) {
        // 1. Assign unique group IDs to items without a group
        for (int i = 0; i < n; ++i)
            if (group[i] < 0)
                group[i] = m + i;  
                
        // 2. Build group dependencies
        vector<vector<int>> beforeGroups(m + n);  
        for (int i = 0; i < n; ++i)
            for (int j : beforeItems[i])
                if (group[j] != group[i])
                    beforeGroups[group[i]].push_back(group[j]);

        // 3. Topologically sort items and groups
        vector<int> items = toposort(beforeItems), groups = toposort(beforeGroups);
        
        // If either sort detects a cycle, return empty
        if (items.empty() || groups.empty())
            return {};
            
        // 4. Rank groups based on their topological order
        vector<int> rank(m + n);
        for (int r = 0; r < m + n; ++r)
            rank[groups[r]] = r;
            
        // 5. Stable sort items by the rank of their group
        ranges::stable_sort(items, {}, [&](int i) { return rank[group[i]]; });  
        return items;
    }
};