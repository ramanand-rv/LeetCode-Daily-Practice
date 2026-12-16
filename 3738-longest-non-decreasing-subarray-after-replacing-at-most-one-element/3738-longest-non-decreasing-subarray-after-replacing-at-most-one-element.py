class Solution:
    def longestSubarray(self, nums: list[int]) -> int:
        n = len(nums)
        if n == 1:
            return 1

        # left[i] = length of longest non-decreasing subarray ending at i
        left = [1] * n
        for i in range(1, n):
            if nums[i-1] <= nums[i]:
                left[i] = left[i-1] + 1

        # right[i] = length of longest non-decreasing subarray starting at i
        right = [1] * n
        for i in range(n-2, -1, -1):
            if nums[i] <= nums[i+1]:
                right[i] = right[i+1] + 1

        ans = max(left)  # No change

        for i in range(n):
            l = left[i-1] if i > 0 else 0
            r = right[i+1] if i + 1 < n else 0

            # Change nums[i], extend left only
            ans = max(ans, l + 1)
            # Change nums[i], extend right only
            ans = max(ans, r + 1)

            # Bridge both sides if possible
            if i > 0 and i + 1 < n and nums[i-1] <= nums[i+1]:
                ans = max(ans, l + 1 + r)

        return ans