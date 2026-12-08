impl Solution {
    pub fn minimum_average_difference(nums: Vec<i32>) -> i32 {
        let n = nums.len();
        let total_sum: i64 = nums.iter().map(|&x| x as i64).sum(); // Calculate total sum
        
        let mut left_sum: i64 = 0;
        let mut min_diff = i64::MAX;
        let mut best_index = 0;
        
        for i in 0..n {
            left_sum += nums[i] as i64; // Move current element to left sum
            
            let left_avg = left_sum / (i as i64 + 1); // Left average
            let right_sum = total_sum - left_sum; // Right sum
            // Right average (0 if right side is empty)
            let right_avg = if i == n - 1 { 0 } else { right_sum / (n as i64 - 1 - i as i64) };
            
            let diff = (left_avg - right_avg).abs(); // Absolute difference
            
            // Strictly less-than ensures we keep the smallest index on ties
            if diff < min_diff {
                min_diff = diff;
                best_index = i;
            }
        }
        
        best_index as i32
    }
}