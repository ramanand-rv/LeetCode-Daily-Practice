impl Solution {
    pub fn minimum_buckets(hamsters: String) -> i32 {
        let n = hamsters.len();
        let bytes = hamsters.as_bytes();
        let mut i = 0;
        let mut bucket_count = 0;

        while i < n {
            // Skip empty spaces to avoid infinite loop
            if bytes[i] == b'.' {
                i += 1;
                continue;
            }

            // If we found a hamster, try to place a bucket to its right first
            if i + 1 < n && bytes[i + 1] == b'.' {
                bucket_count += 1;
                i += 3; // Skip the positions covered by the bucket
            } 
            // If right is not possible, try to place a bucket to its left
            else if i > 0 && bytes[i - 1] == b'.' {
                bucket_count += 1;
                i += 1; // Move to the next index
            } 
            // If neither left nor right is empty, the hamster cannot be fed
            else {
                return -1;
            }
        }
        
        bucket_count
    }
}