impl Solution {
    pub fn sub_array_ranges(nums: Vec<i32>) -> i64 {
        let n = nums.len();
        let mut ans: i64 = 0;

        // Fix each starting index i and expand to the right
        for i in 0..n {
            let mut lo = nums[i] as i64;
            let mut hi = nums[i] as i64;
            // Expand subarray ending at each position
            for j in (i + 1)..n {
                let x = nums[j] as i64;
                lo = lo.min(x);
                hi = hi.max(x);
                ans += hi - lo; 
            }
        }

        ans
    }
}