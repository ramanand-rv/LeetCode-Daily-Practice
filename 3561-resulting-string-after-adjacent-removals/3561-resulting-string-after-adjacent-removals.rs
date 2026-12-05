impl Solution {
    pub fn resulting_string(s: String) -> String {
        let mut stack: Vec<char> = Vec::with_capacity(s.len());

        // Helper function to check if characters are consecutive
        let are_consecutive = |a: char, b: char| -> bool {
            let diff = (a as i32 - b as i32).abs();
            // 1 for normal neighbors, 25 for 'a' and 'z'
            diff == 1 || diff == 25
        };

        for c in s.chars() {
            // If stack is not empty and top cancels with current char
            if let Some(&top) = stack.last() {
                if are_consecutive(top, c) {
                    stack.pop(); // Cancel the pair
                    continue;
                }
            }
            stack.push(c); // Add to stack
        }

        stack.into_iter().collect()
    }
}