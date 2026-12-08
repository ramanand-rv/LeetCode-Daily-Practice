class Solution:
    def minimumAverageDifference(self, nums: list[int]) -> int:
        n = len(nums)
        total_sum = sum(nums)  # Calculate total sum of the array

        left_sum = 0
        min_diff = float("inf")
        best_index = 0

        for i in range(n):
            left_sum += nums[i]  # Move current element to left sum

            left_avg = left_sum // (i + 1)  # Left average
            right_sum = total_sum - left_sum  # Right sum
            # Right average (0 if right side is empty)
            right_avg = 0 if i == n - 1 else right_sum // (n - 1 - i)

            diff = abs(left_avg - right_avg)  # Absolute difference

            # Strictly less-than ensures we keep the smallest index on ties
            if diff < min_diff:
                min_diff = diff
                best_index = i

        return best_index
