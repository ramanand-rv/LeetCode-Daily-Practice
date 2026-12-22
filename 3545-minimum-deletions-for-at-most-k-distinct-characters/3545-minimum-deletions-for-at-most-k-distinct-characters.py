class Solution:
    def minDeletion(self, s: str, k: int) -> int:
        from collections import Counter

        # Count frequency of each character
        freq = Counter(s)
        counts = list(freq.values())

        # Sort ascending so least frequent characters are first
        counts.sort()

        # Number of character types we must eliminate completely
        d = len(counts) - k
        if d <= 0:
            return 0  # Already have at most k distinct characters

        # Remove the d least frequent character types entirely
        return sum(counts[:d])