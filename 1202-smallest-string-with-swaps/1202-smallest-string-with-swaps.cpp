class DSU {
    vector<int> parent, rank;

public:
    DSU(int n) : parent(n), rank(n) { iota(parent.begin(), parent.end(), 0); }

    int find(int x) {
        // Path compression
        while (parent[x] != x)
            x = parent[x] = parent[parent[x]];
        return x;
    }

    void unite(int x, int y) {
        x = find(x), y = find(y);
        if (x == y)
            return;
        // Union by rank
        if (rank[x] < rank[y])
            swap(x, y);
        parent[y] = x;
        if (rank[x] == rank[y])
            rank[x]++;
    }
};

class Solution {
public:
    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        int n = s.size();
        DSU dsu(n);

        // Connect indices
        for (auto& pair : pairs)
            dsu.unite(pair[0], pair[1]);

        vector<int> root(n);
        vector<string> groups(n);

        // Group characters by their root
        for (int i = 0; i < n; i++) {
            root[i] = dsu.find(i);
            groups[root[i]] += s[i];
        }

        // Sort each group in descending order (so we can pop the smallest from
        // the back)
        for (auto& chars : groups) {
            sort(chars.begin(), chars.end(), greater<char>());
        }

        // Reconstruct the string
        for (int i = 0; i < n; i++) {
            s[i] =
                groups[root[i]].back(); // Get the smallest available character
            groups[root[i]].pop_back(); // Remove it from the group
        }

        return s;
    }
};