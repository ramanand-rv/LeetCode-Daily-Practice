impl Solution {
    pub fn can_make_subsequence(s: String, t: String) -> bool {
        let s = s.as_bytes();
        let t = t.as_bytes();
        let n = s.len();
        let mut a = 0;
        let mut b = 0;

        for &c in t {
            // 1. Try matching without replacement
            if a < n && c == s[a] {
                a += 1;
            }
            
            // 2. a must be at least b + 1
            a = a.max(b + 1);
            
            // 3. Try matching with one replacement available
            if b < n && c == s[b] {
                b += 1;
            }
            
            // 4. If a reaches the end, we successfully matched
            if a == n {
                return true;
            }
        }
        false
    }
}