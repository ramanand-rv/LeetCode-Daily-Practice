impl Solution {
    pub fn longest_arithmetic(nums: Vec<i32>) -> i32 {
        let n = nums.len();
        let m = n + 1;

        // d[1..n-1] are real differences; d[0], d[n] are NaN sentinels
        let mut d = vec![f64::NAN; m];
        for j in 1..n {
            d[j] = (nums[j] - nums[j - 1]) as f64;
        }

        // left[j] = run of equal differences ending at j
        // right[j] = run of equal differences starting at j
        let mut left = vec![1i32; m];
        let mut right = vec![1i32; m];

        for j in 1..m {
            if d[j] == d[j - 1] {
                left[j] = left[j - 1] + 1;
            }
        }

        for j in (0..m - 1).rev() {
            if d[j] == d[j + 1] {
                right[j] = right[j + 1] + 1;
            }
        }

        // Best without bridging
        let mut ans = *left.iter().max().unwrap() + 1;

        // Try replacing nums[j], affecting d[j] and d[j+1]
        for j in 1..(m - 2) {
            let s = d[j] + d[j + 1]; // both new differences become s / 2

            // Compare doubled values to avoid division
            let l = if 2.0 * d[j - 1] == s { left[j - 1] } else { 0 };
            let r = if 2.0 * d[j + 2] == s { right[j + 2] } else { 0 };

            ans = ans.max(l + 2 + r);
        }

        // ans counts differences; add 1 for elements
        ans.min(n as i32 - 1) + 1
    }
}