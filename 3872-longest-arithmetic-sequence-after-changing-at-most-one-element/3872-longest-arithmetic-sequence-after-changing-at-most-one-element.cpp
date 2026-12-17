class Solution {
public:
/*
    int longestArithmetic(vector<int>& nums) {
        int n = nums.size();
        int m = n + 1;

        // d[1..n-1] are real differences; d[0], d[n] are NaN sentinels
        vector<double> d(m, NAN);
        for (int j = 1; j < n; j++) {
            d[j] = nums[j] - nums[j - 1];
        }

        // left[j] = length of equal-difference run ending at j
        // right[j] = length of equal-difference run starting at j
        vector<int> left(m, 1), right(m, 1);

        for (int j = 1; j < m; j++) {
            if (d[j] == d[j - 1]) {
                left[j] = left[j - 1] + 1;
            }
        }

        for (int j = m - 2; j >= 0; j--) {
            if (d[j] == d[j + 1]) {
                right[j] = right[j + 1] + 1;
            }
        }

        // A run plus one extra difference obtained by replacing an edge element
        int ans = *max_element(left.begin(), left.end()) + 1;

        // Try replacing nums[j], which changes d[j] and d[j+1]
        for (int j = 1; j < m - 2; j++) {
            double s = d[j] + d[j + 1]; // both new differences become s / 2

            // Compare doubled values to avoid floating-point division
            int l = (2 * d[j - 1] == s) ? left[j - 1] : 0;
            int r = (2 * d[j + 2] == s) ? right[j + 2] : 0;

            ans = max(ans, l + 2 + r);
        }

        // ans is number of differences; convert to number of elements
        return min(ans, n - 1) + 1;
    }
*/

    int longestArithmetic(vector<int>& nums) {
        int n = nums.size();
        int res = 3;
        int len = 2;

        for(int i=2; i<n; i++){
            if(nums[i] - nums[i-1] == nums[i-1] - nums[i-2]) len++;
            else len = 2;

            res = max(res, min(len+1, n));
        }

        for(int i=1; i+1<n; i++){
            int gap = nums[i+1] - nums[i-1];

            if(gap % 2 != 0) continue;

            int diff = gap/2;

            if(nums[i] == nums[i-1] + diff) continue;

            int leftLen = 1;
            for(int l=i-1; l>=1 && nums[l] - nums[l-1] == diff; l--) leftLen++;

            int rightLen = 1;
            for(int r=i+1; r+1<n && nums[r+1] - nums[r] == diff; r++) rightLen++;

            res = max(res, leftLen + 1 + rightLen);
        }
        return res;
    }

};