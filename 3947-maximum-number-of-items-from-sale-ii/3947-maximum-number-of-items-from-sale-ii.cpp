class Solution {
public:
    int maximumSaleItems(vector<vector<int>>& items, int budget) {
        int n = items.size();
        vector<int> cnt(n + 1, 0);

        // Count how many items have each factor
        for (auto& it : items)
            cnt[it[0]]++;

        vector<int> mult(n + 1, 0);
        // For each factor f, count all items whose factor is a multiple of f
        for (int f = 1; f <= n; f++) {
            for (int m = f; m <= n; m += f) {
                mult[f] += cnt[m];
            }
        }

        int minP = INT_MAX;
        vector<pair<int, int>> cand; // (price, max_gain)

        for (auto& it : items) {
            int f = it[0], p = it[1];
            minP = min(minP, p);
            int g = mult[f] -
                    1; // Max number of free copies we can get from this item
            if (g > 0) {
                cand.emplace_back(p, g);
            }
        }

        // Sort candidates by price ascending
        sort(cand.begin(), cand.end());

        long long spent = 0, total = 0, B = budget;

        for (auto& [p, g] : cand) {
            // If the item is more expensive than 2 cheapest items, it's not
            // worth it
            if (p > 2LL * minP)
                break;

            // Buy as many as possible within budget, up to the limit g
            long long can = min((long long)g, (B - spent) / p);
            total += can * 2; // Each purchase gives 2 items (1 bought + 1 free)
            spent += can * p;
        }

        // Spend remaining budget on the cheapest item (1 item per purchase)
        total += (B - spent) / minP;

        return (int)total;
    }
};