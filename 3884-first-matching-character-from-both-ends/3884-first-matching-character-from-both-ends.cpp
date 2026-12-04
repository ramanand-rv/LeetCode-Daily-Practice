class Solution {
public:
    int firstMatchingIndex(string s) {
        int n = s.size();
        // Iterate only up to the middle to avoid checking the same mirrored
        // pairs twice
        for (int i = 0; i <= n / 2; ++i) {
            // Check if the character matches its mirrored counterpart
            if (s[i] == s[n - i - 1]) {
                return i; // Return the first matching index
            }
        }
        return -1; // Return -1 if no such index exists
    }
};