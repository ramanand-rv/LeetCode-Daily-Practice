class Solution {
public:
    long long minimumCost(vector<int>& nums, vector<int>& cost, int k) {
        int n = nums.size();

        // P[i] = sum nums[0..i-1], C[i] = sum cost[0..i-1]
        vector<long long> P(n + 1, 0), C(n + 1, 0);
        for (int i = 0; i < n; i++) {
            P[i + 1] = P[i] + nums[i];
            C[i + 1] = C[i] + cost[i];
        }

        const long long INF = LLONG_MAX / 4;
        vector<long long> dp(n + 1, INF);
        dp[0] = 0;

        // Try every possible start l of the next group
        for (int l = 0; l < n; l++) {
            // Starting a group at l charges k * suffix cost from l
            long long base = dp[l] + 1LL * k * (C[n] - C[l]);

            // Try every possible end r-1 of this group
            for (int r = l + 1; r <= n; r++) {
                // P[r] is prefix nums through the group end
                long long candidate = base + P[r] * (C[r] - C[l]);
                dp[r] = min(dp[r], candidate);
            }
        }

        return dp[n];
    }
};