class Solution {
public:
    long long subArrayRanges(vector<int>& nums) {
        long long ans = 0;
        // Fix each starting index i and expand to the right
        for (int i = 0; i < ssize(nums); i++) {
            long long lo = nums[i], hi = nums[i];
            // Expand subarray ending at each position
            for (long long x : nums | views::drop(i + 1)) {
                lo = min(lo, x); // current min
                hi = max(hi, x); // current max
                ans += hi - lo;  
            }
        }
        return ans;
    }
};