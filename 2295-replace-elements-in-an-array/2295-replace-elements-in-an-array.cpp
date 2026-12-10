class Solution {
public:
    vector<int> arrayChange(vector<int>& nums,
                            vector<vector<int>>& operations) {
        unordered_map<int, int> tbl;

        // Process operations in reverse: tbl[x] = what x finally becomes
        for (int i = (int)operations.size() - 1; i >= 0; --i) {
            int from = operations[i][0], to = operations[i][1];
            if (tbl.count(to))
                tbl[from] = tbl[to]; // 'to' will change again later
            else
                tbl[from] = to;
        }

        // Apply final mapping to nums
        for (int i = 0; i < (int)nums.size(); ++i)
            if (tbl.count(nums[i]))
                nums[i] = tbl[nums[i]];

        return nums;
    }
};