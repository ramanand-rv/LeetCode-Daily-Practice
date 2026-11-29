class Solution {
public:
    vector<bool> friendRequests(int n, vector<vector<int>>& restrictions,
                                vector<vector<int>>& requests) {
        vector<int> parent(n);
        iota(parent.begin(), parent.end(),
             0); // Each person is their own parent initially

        // Path halving for faster finds
        auto find = [&](int i) {
            while (parent[i] != i) {
                parent[i] = parent[parent[i]]; // path compression
                i = parent[i];
            }
            return i;
        };

        vector<bool> result;
        for (auto& req : requests) {
            int u = find(req[0]);
            int v = find(req[1]);

            // Check if merging u and v violates any restriction
            bool ok = ranges::none_of(restrictions, [&](auto& res) {
                int x = find(res[0]);
                int y = find(res[1]);
                // If the restriction's two groups are exactly u and v, merging
                // is blocked
                return (x == u && y == v) || (x == v && y == u);
            });

            if (ok) {
                parent[v] = u; // Merge v's group into u's group
            }
            result.push_back(ok);
        }
        return result;
    }
};