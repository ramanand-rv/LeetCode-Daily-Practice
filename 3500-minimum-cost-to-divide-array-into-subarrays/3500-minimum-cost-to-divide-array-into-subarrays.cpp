class Solution {
/*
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
*/

/*
private:
    int n;
    long long memo[1001];

    long long solve(int l, int k, vector<long long>& pfnum, vector<long long>& pfcost) {
        if (l == n) return 0; // Base case

        if(memo[l] != -1) return memo[l];
        
        long long best = LLONG_MAX;
        long long costSumTillL = (l > 0) ? pfcost[l-1] : 0; // [0..l] cost sum
        long long costSumFromLToN = pfcost[n-1] - costSumTillL; // [l..n-1] cost sum

        for (int r = l; r < n; r++) {
            long long subArrCostSum_lr = pfcost[r] - costSumTillL; // [l..r] cost sum
            long long curSubArrCost = (pfnum[r] * subArrCostSum_lr) + (k * costSumFromLToN); // X * Y

            best = min(best, curSubArrCost + solve(r+1, k, pfnum, pfcost));
            
        }
        return memo[l] = best;
    }
 
public:
    long long minimumCost(vector<int>& nums, vector<int>& cost, int k) {
        n = nums.size();

        vector<long long> pfnum(n), pfcost(n);
        pfnum[0] = nums[0];
        pfcost[0] = cost[0];

        for (int idx = 1; idx < n; idx++) {
            pfnum[idx] = pfnum[idx - 1] + nums[idx];
            pfcost[idx] = pfcost[idx - 1] + cost[idx];
        }

        memset(memo, -1, sizeof(memo));

        return solve(0, k, pfnum, pfcost);
    }
*/
public:
    long long minimumCost(vector<int>& nums, vector<int>& cost, int k){
        int n = nums.size();
        vector<int> pfnum(n);
        vector<int> pfcost(n);

        pfnum[0] = nums[0];
        pfcost[0] = cost[0];

        for(int idx=1;idx<n;idx++){
            pfnum[idx] = pfnum[idx -1] + nums[idx];
            pfcost[idx] = pfcost[idx -1] + cost[idx];
        }
        
        long long dp[1001];
        dp[n] = 0;

        for(int l=n-1; l>=0; l--){
            long long best = LLONG_MAX;
            long long costSumTillL = (l > 0) ? pfcost[l-1] : 0;
            long long costSumLtoN = pfcost[n-1] - costSumTillL;

            for(int r=l;r<n;r++){
                long long subArrCostSum_lr = pfcost[r] - costSumTillL;
                long long curSubArrCost = (pfnum[r] * subArrCostSum_lr) + (k * costSumLtoN);
                best = min(best, curSubArrCost + dp[r + 1]);
            }
            dp[l] = best;
        }
        return dp[0];
    }

};