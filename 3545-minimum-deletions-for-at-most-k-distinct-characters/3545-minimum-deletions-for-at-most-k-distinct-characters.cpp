class Solution {
public:
    int minDeletion(string s, int k) {
        int freq[26] = {};
        // Count frequency of each character
        for (char c : s) freq[c - 'a']++;

        vector<int> counts;
        // Collect non-zero frequencies only
        for (int f : freq) if (f > 0) counts.push_back(f);

        // Sort ascending so least frequent characters are first
        sort(counts.begin(), counts.end());

        // Number of character types we need to remove entirely
        int d = (int)counts.size() - k;
        if (d <= 0) return 0; // Already have at most k distinct characters

        int ans = 0;
        // Delete all occurrences of the d least frequent character types
        for (int i = 0; i < d; i++) ans += counts[i];
        return ans;
    }
};