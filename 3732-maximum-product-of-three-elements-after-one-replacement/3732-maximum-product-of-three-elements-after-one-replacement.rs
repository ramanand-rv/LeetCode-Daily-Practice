impl Solution {
    pub fn max_product(nums: Vec<i32>) -> i64 {
        // Track the two largest absolute values
        let mut a: i64 = 0;
        let mut b: i64 = 0;

        for &x in &nums {
            let x = (x as i64).abs(); // We only care about magnitude
            
            // If x is larger than the current largest, shift the old largest to second largest
            if x > a {
                b = a;
                a = x;
            } 
            // Otherwise, check if it's larger than the second largest
            else if x > b {
                b = x;
            }
        }

        // The maximum product is the two largest magnitudes multiplied by 100,000
        a * b * 100_000
    }
}