class Solution:
    def maxProduct(self, nums: list[int]) -> int:
        # Track the two largest absolute values
        a = 0
        b = 0

        for x in nums:
            x = abs(x) # We only care about magnitude
            
            # If x is larger than the current largest, shift the old largest to second largest
            if x > a:
                b = a
                a = x
            # Otherwise, check if it's larger than the second largest
            elif x > b:
                b = x

        # The maximum product is the two largest magnitudes multiplied by 100,000
        return a * b * 100000