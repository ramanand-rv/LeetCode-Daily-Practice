class Solution:
    def replaceDigits(self, s: str) -> str:
        # Convert to list since strings are immutable in Python
        arr = list(s)

        # Iterate through odd indices (the digit positions)
        for i in range(1, len(arr), 2):
            # Shift the previous letter by the digit value
            arr[i] = chr(ord(arr[i - 1]) + int(arr[i]))

        return "".join(arr)
