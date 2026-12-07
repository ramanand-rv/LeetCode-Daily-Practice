class Solution {
public:
    int minimumBuckets(string hamsters) {
        int n = hamsters.size();
        int i = 0, bucketCount = 0;

        while (i < n) {
            // Skip empty spaces to avoid infinite loop
            if (hamsters[i] == '.') {
                i++;
                continue;
            }

            // If we found a hamster, try to place a bucket to its right first
            // (Right is preferred because it can also feed the next hamster)
            if (i + 1 < n && hamsters[i + 1] == '.') {
                bucketCount++;
                i += 3; // Bucket at i+1 feeds i, i+1, and i+2. Skip ahead.
            }
            // If right is not possible, try to place a bucket to its left
            else if (i - 1 >= 0 && hamsters[i - 1] == '.') {
                bucketCount++;
                i++; // Bucket at i-1 feeds i-1, i, and i+1. Move to next index.
            }
            // If neither left nor right is empty, this hamster cannot be fed
            else {
                return -1;
            }
        }
        return bucketCount;
    }
};