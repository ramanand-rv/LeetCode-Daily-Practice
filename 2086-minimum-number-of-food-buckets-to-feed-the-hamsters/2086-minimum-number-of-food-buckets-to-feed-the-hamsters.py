class Solution:
    def minimumBuckets(self, hamsters: str) -> int:
        n = len(hamsters)
        i = 0
        bucket_count = 0

        while i < n:
            # Skip empty spaces to avoid infinite loop
            if hamsters[i] == '.':
                i += 1
                continue

            # If we found a hamster, try to place a bucket to its right first
            if i + 1 < n and hamsters[i + 1] == '.':
                bucket_count += 1
                i += 3 # Skip the positions covered by the bucket
            # If right is not possible, try to place a bucket to its left
            elif i - 1 >= 0 and hamsters[i - 1] == '.':
                bucket_count += 1
                i += 1 # Move to the next index
            # If neither left nor right is empty, the hamster cannot be fed
            else:
                return -1
                
        return bucket_count