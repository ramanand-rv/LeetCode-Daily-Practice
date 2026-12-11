class Solution:
    def canMakeSubsequence(self, s: str, t: str) -> bool:
        a = 0
        b = 0
        n = len(s)

        for c in t:
            # 1. Try matching without replacement
            if a < n and c == s[a]:
                a += 1
                
            # 2. a must be at least b + 1
            a = max(a, b + 1)
            
            # 3. Try matching with one replacement available
            if b < n and c == s[b]:
                b += 1
                
            # 4. If a reaches the end, we successfully matched
            if a == n:
                return True
                
        return False