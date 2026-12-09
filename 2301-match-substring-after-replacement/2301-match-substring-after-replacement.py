class Solution:
    def matchReplacement(self, s: str, sub: str, mappings: list[list[str]]) -> bool:
        # Create a 128x128 boolean matrix for character mappings
        can_map = [[False] * 128 for _ in range(128)]

        # Self-mappings are always allowed
        for c in range(128):
            can_map[c][c] = True

        # Apply given mappings
        for a, b in mappings:
            can_map[ord(a)][ord(b)] = True

        n = len(s)
        m = len(sub)

        # Slide a window of size m over s
        for i in range(n - m + 1):
            j = 0
            # Check if sub can map to the current window s[i ... i + m - 1]
            while j < m and can_map[ord(sub[j])][ord(s[i + j])]:
                j += 1
            if j == m:
                return True  # Entire substring matched

        return False
