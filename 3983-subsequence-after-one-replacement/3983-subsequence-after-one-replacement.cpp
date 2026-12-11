class Solution {
public:
    bool canMakeSubsequence(string s, string t) {
        int a = 0, b = 0, n = s.size();

        for (char c : t) {
            // Try matching without replacement (advance a if match)
            if (c == s[a])
                a++;

            // a must be at least b + 1 (one step ahead of b)
            a = max(a, b + 1);

            // Try matching with one replacement available (advance b if
            // match)
            if (c == s[b])
                b++;

            // If a reaches the end, we successfully matched
            if (a == n)
                return true;
        }
        return false;
    }
};