class Solution:
    def firstMatchingIndex(self, s: str) -> int:
        n = len(s)
        # Iterate only up to the middle to avoid redundant checks
        for i in range(n // 2 + 1):
            # Check if the character matches its mirrored counterpart
            if s[i] == s[n - i - 1]:
                return i  # Return the first matching index
        return -1  # Return -1 if no match is found
