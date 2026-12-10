class Solution:
    def arrayChange(self, nums: list[int], operations: list[list[int]]) -> list[int]:
        tbl = {}

        # Process operations in reverse: tbl[x] = what x finally becomes
        for from_val, to_val in reversed(operations):
            # If 'to_val' is already mapped, it will change later, so from maps to that final value
            if to_val in tbl:
                tbl[from_val] = tbl[to_val]
            else:
                tbl[from_val] = to_val

        # Apply final mapping to nums
        for i in range(len(nums)):
            if nums[i] in tbl:
                nums[i] = tbl[nums[i]]

        return nums
