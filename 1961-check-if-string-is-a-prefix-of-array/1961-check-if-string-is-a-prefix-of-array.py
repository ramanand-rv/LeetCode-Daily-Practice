class Solution:
    def isPrefixString(self, s: str, words: list[str]) -> bool:
        i = 0
        for word in words:
            # Compare word with slice of s starting at i
            if s[i:i + len(word)] != word:
                return False
            i += len(word)
            if i == len(s):
                return True
        return False