impl Solution {
    pub fn longest_subarray(nums: Vec<i32>) -> i32 {
        let n = nums.len();
        if n == 1 { return 1; }

        // left[i] = length of longest non-decreasing subarray ending at i
        let mut left = vec![1; n];
        for i in 1..n {
            if nums[i-1] <= nums[i] {
                left[i] = left[i-1] + 1;
            }
        }

        // right[i] = length of longest non-decreasing subarray starting at i
        let mut right = vec![1; n];
        for i in (0..n-1).rev() {
            if nums[i] <= nums[i+1] {
                right[i] = right[i+1] + 1;
            }
        }

        let mut ans = *left.iter().max().unwrap(); // No change

        for i in 0..n {
            let l = if i > 0 { left[i-1] } else { 0 };
            let r = if i + 1 < n { right[i+1] } else { 0 };

            // Change nums[i], extend left only
            ans = ans.max(l + 1);
            // Change nums[i], extend right only
            ans = ans.max(r + 1);

            // Bridge both sides if possible
            if i > 0 && i + 1 < n && nums[i-1] <= nums[i+1] {
                ans = ans.max(l + 1 + r);
            }
        }

        ans
    }
}