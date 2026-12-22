impl Solution {
    pub fn min_deletion(s: String, k: i32) -> i32 {
        let mut freq = [0i32; 26];

        // Count frequency of each character
        for b in s.bytes() {
            freq[(b - b'a') as usize] += 1;
        }

        // Collect non-zero frequencies only
        let mut counts: Vec<i32> = freq.iter().copied().filter(|&f| f > 0).collect();

        // Sort ascending so least frequent characters are first
        counts.sort_unstable();

        // Number of character types we must eliminate completely
        let d = counts.len() as i32 - k;
        if d <= 0 {
            return 0; // Already have at most k distinct characters
        }

        // Sum the d least frequent character counts
        counts.iter().take(d as usize).sum()
    }
}