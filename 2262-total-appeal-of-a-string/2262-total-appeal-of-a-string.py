class Solution:
    def appealSum(self, s: str) -> int:
        last = [0] * 26  # last position (1-based) of each character
        cur = 0          # total appeal of substrings ending at current index
        ans = 0          # total appeal of all substrings

        for i, ch in enumerate(s):
            c = ord(ch) - ord('a')
            # Substrings ending at i that gain a new distinct char 'c'
            cur += (i + 1) - last[c]
            ans += cur
            last[c] = i + 1

        return ans