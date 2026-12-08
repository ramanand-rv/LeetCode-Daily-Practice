class Solution {
public:
    int minimumAverageDifference(vector<int>& nums) {
        int n = nums.size();
        long long total_sum = 0;

        // Calculate total sum of the array
        for (int x : nums)
            total_sum += x;

        long long left_sum = 0;
        long long min_diff = LLONG_MAX;
        int best_index = 0;

        for (int i = 0; i < n; ++i) {
            left_sum += nums[i]; // Move current element to left sum

            long long left_avg = left_sum / (i + 1);    // Left average
            long long right_sum = total_sum - left_sum; // Right sum
            // Right average (0 if right side is empty)
            long long right_avg = (i == n - 1) ? 0 : right_sum / (n - 1 - i);

            long long diff = abs(left_avg - right_avg); // Absolute difference

            // Strictly less-than ensures we keep the smallest index on ties
            if (diff < min_diff) {
                min_diff = diff;
                best_index = i;
            }
        }

        return best_index;
    }
};