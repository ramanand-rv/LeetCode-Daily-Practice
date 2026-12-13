impl Solution {
    pub fn replace_digits(s: String) -> String {
        // Convert to bytes for easy mutation
        let mut bytes = s.into_bytes();
        
        // Iterate through odd indices (the digit positions)
        for i in (1..bytes.len()).step_by(2) {
            // Shift the previous letter by the digit value
            // bytes[i] - b'0' gives the integer digit value
            bytes[i] = bytes[i - 1] + (bytes[i] - b'0');
        }
        
        // Convert back to String (safe since ASCII is valid UTF-8)
        String::from_utf8(bytes).unwrap()
    }
}