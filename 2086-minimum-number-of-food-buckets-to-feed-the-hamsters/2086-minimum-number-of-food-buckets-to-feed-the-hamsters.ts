function minimumBuckets(hamsters: string): number {
    const n = hamsters.length;
    let i = 0;
    let bucketCount = 0;

    while (i < n) {
        // Skip empty spaces to avoid infinite loop
        if (hamsters[i] === '.') {
            i++;
            continue;
        }

        // If we found a hamster, try to place a bucket to its right first
        if (i + 1 < n && hamsters[i + 1] === '.') {
            bucketCount++;
            i += 3; // Skip the positions covered by the bucket
        }
        // If right is not possible, try to place a bucket to its left
        else if (i - 1 >= 0 && hamsters[i - 1] === '.') {
            bucketCount++;
            i++; // Move to the next index
        }
        // If neither left nor right is empty, the hamster cannot be fed
        else {
            return -1;
        }
    }
    return bucketCount;
}