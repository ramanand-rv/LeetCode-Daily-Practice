impl Solution {
    pub fn appeal_sum(s: String) -> i64 {
        let mut last = [0i64; 26]; // last position (1-based)
        let mut cur: i64 = 0;      // total appeal of substrings ending at i
        let mut ans: i64 = 0;      // total appeal of all substrings

        for (i, b) in s.bytes().enumerate() {
            let c = (b - b'a') as usize;
            // Substrings ending at i that gain a new distinct char 'c'
            cur += (i as i64 + 1) - last[c];
            ans += cur;
            last[c] = i as i64 + 1;
        }

        ans
    }
}