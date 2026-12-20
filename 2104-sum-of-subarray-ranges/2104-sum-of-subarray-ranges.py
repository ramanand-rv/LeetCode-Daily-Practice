class Solution:
    def subArrayRanges(self, nums: list[int]) -> int:
        ans = 0
        n = len(nums)

        # Fix each starting index i and expand to the right
        for i in range(n):
            lo = hi = nums[i]
            # Expand subarray ending at each position
            for j in range(i + 1, n):
                lo = min(lo, nums[j])
                hi = max(hi, nums[j])
                ans += hi - lo 

        return ans
