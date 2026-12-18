class Solution:
    def minimumCost(self, nums: list[int], cost: list[int], k: int) -> int:
        n = len(nums)

        # P[i] = sum nums[0..i-1], C[i] = sum cost[0..i-1]
        P = [0] * (n + 1)
        C = [0] * (n + 1)

        for i in range(n):
            P[i + 1] = P[i] + nums[i]
            C[i + 1] = C[i] + cost[i]

        INF = 10**30
        dp = [INF] * (n + 1)
        dp[0] = 0

        # Try every possible start l of the next group
        for l in range(n):
            # Starting a group at l charges k * suffix cost from l
            base = dp[l] + k * (C[n] - C[l])

            # Try every possible end r-1 of this group
            for r in range(l + 1, n + 1):
                # P[r] is prefix nums through the group end
                candidate = base + P[r] * (C[r] - C[l])
                if candidate < dp[r]:
                    dp[r] = candidate

        return dp[n]
