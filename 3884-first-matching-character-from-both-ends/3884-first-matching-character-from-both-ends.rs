impl Solution {
    pub fn first_matching_index(s: String) -> i32 {
        let n = s.len();
        let bytes = s.as_bytes();
        
        // Iterate only up to the middle to avoid redundant checks
        for i in 0..=(n / 2) {
            // Check if the character matches its mirrored counterpart
            if bytes[i] == bytes[n - i - 1] {
                return i as i32; // Return the first matching index
            }
        }
        -1 // Return -1 if no match is found
    }
}