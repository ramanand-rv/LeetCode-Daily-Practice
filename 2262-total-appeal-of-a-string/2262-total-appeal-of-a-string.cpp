class Solution {
public:
    long long appealSum(string s) {
        int last[26] = {};       // last position (1-based) of each character
        long long cur = 0;       // total appeal of substrings ending at current index
        long long ans = 0;       // total appeal of all substrings

        for (int i = 0; i < s.size(); i++) {
            int c = s[i] - 'a';
            // Substrings ending at i that get a new distinct char 'c'
            cur += (i + 1) - last[c];
            ans += cur;          // add all substrings ending at i
            last[c] = i + 1;     // update last occurrence
        }

        return ans;
    }
};