function minimumCost(nums: number[], cost: number[], k: number): number {
    const n = nums.length;

    // P[i] = sum nums[0..i-1], C[i] = sum cost[0..i-1]
    const P: number[] = new Array(n + 1).fill(0);
    const C: number[] = new Array(n + 1).fill(0);

    for (let i = 0; i < n; i++) {
        P[i + 1] = P[i] + nums[i];
        C[i + 1] = C[i] + cost[i];
    }

    const INF = Number.MAX_VALUE;
    const dp: number[] = new Array(n + 1).fill(INF);
    dp[0] = 0;

    // Try every possible start l of the next group
    for (let l = 0; l < n; l++) {
        // Starting a group at l charges k * suffix cost from l
        const base = dp[l] + k * (C[n] - C[l]);

        // Try every possible end r-1 of this group
        for (let r = l + 1; r <= n; r++) {
            // P[r] is prefix nums through the group end
            const candidate = base + P[r] * (C[r] - C[l]);
            if (candidate < dp[r]) dp[r] = candidate;
        }
    }

    return dp[n];
}