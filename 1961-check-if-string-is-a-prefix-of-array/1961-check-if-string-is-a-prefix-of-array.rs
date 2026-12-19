impl Solution {
    pub fn is_prefix_string(s: String, words: Vec<String>) -> bool {
        let mut i = 0usize;
        for word in &words {
            // Compare word with slice of s starting at i
            if s.get(i..i + word.len()) != Some(word.as_str()) {
                return false;
            }
            i += word.len();
            if i == s.len() {
                return true;
            }
        }
        false
    }
}