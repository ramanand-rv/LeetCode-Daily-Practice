class Solution {
public:
    long long maxProduct(vector<int>& nums) {
        int n = nums.size();
        long long maxEl = 0, secMaxEl = 0;

        for (int& x : nums) {
            if (abs(x) > maxEl) {
                secMaxEl = maxEl;
                maxEl = abs(x);
            } else if (abs(x) > secMaxEl) {
                secMaxEl = abs(x);
            }
        }

        return maxEl * secMaxEl * 1e5;
    }
};