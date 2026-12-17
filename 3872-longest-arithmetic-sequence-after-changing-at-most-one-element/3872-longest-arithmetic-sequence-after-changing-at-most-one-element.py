class Solution:
    def longestArithmetic(self, nums: list[int]) -> int:
        n = len(nums)
        m = n + 1

        # d[1..n-1] are real differences; d[0], d[n] are NaN sentinels
        d = [float('nan')] * m
        for j in range(1, n):
            d[j] = nums[j] - nums[j - 1]

        # left[j] = run of equal differences ending at j
        # right[j] = run of equal differences starting at j
        left = [1] * m
        right = [1] * m

        for j in range(1, m):
            if d[j] == d[j - 1]:
                left[j] = left[j - 1] + 1

        for j in range(m - 2, -1, -1):
            if d[j] == d[j + 1]:
                right[j] = right[j + 1] + 1

        # Best without bridging
        ans = max(left) + 1

        # Try replacing nums[j], affecting d[j] and d[j+1]
        for j in range(1, m - 2):
            s = d[j] + d[j + 1]  # both new differences become s / 2

            # Compare doubled values to avoid division
            l = left[j - 1] if 2 * d[j - 1] == s else 0
            r = right[j + 2] if 2 * d[j + 2] == s else 0

            ans = max(ans, l + 2 + r)

        # ans counts differences; add 1 for elements
        return min(ans, n - 1) + 1