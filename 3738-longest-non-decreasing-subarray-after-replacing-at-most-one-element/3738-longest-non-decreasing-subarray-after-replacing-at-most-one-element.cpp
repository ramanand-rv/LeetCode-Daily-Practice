class Solution {
public:
    int longestSubarray(vector<int>& nums) {
        int n = nums.size();
        if (n == 1) return 1;

        // left[i] = length of longest non-decreasing subarray ending at i
        vector<int> left(n, 1);
        for (int i = 1; i < n; i++) {
            if (nums[i-1] <= nums[i])
                left[i] = left[i-1] + 1;
        }

        // right[i] = length of longest non-decreasing subarray starting at i
        vector<int> right(n, 1);
        for (int i = n - 2; i >= 0; i--) {
            if (nums[i] <= nums[i+1])
                right[i] = right[i+1] + 1;
        }

        // No change needed
        int ans = *max_element(left.begin(), left.end());

        for (int i = 0; i < n; i++) {
            int l = (i > 0) ? left[i-1] : 0;
            int r = (i + 1 < n) ? right[i+1] : 0;

            // Change nums[i] to extend only left side
            ans = max(ans, l + 1);
            // Change nums[i] to extend only right side
            ans = max(ans, r + 1);

            // Bridge both sides if possible
            if (i > 0 && i + 1 < n && nums[i-1] <= nums[i+1]) {
                ans = max(ans, l + 1 + r);
            }
        }

        return ans;
    }
};