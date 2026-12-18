impl Solution {
    pub fn minimum_cost(nums: Vec<i32>, cost: Vec<i32>, k: i32) -> i64 {
        let n = nums.len();

        // P[i] = sum nums[0..i-1], C[i] = sum cost[0..i-1]
        let mut P = vec![0i64; n + 1];
        let mut C = vec![0i64; n + 1];

        for i in 0..n {
            P[i + 1] = P[i] + nums[i] as i64;
            C[i + 1] = C[i] + cost[i] as i64;
        }

        let inf = i64::MAX / 4;
        let mut dp = vec![inf; n + 1];
        dp[0] = 0;

        // Try every possible start l of the next group
        for l in 0..n {
            // Starting a group at l charges k * suffix cost from l
            let base = dp[l] + (k as i64) * (C[n] - C[l]);

            // Try every possible end r-1 of this group
            for r in (l + 1)..=n {
                // P[r] is prefix nums through the group end
                let candidate = base + P[r] * (C[r] - C[l]);
                if candidate < dp[r] {
                    dp[r] = candidate;
                }
            }
        }

        dp[n]
    }
}