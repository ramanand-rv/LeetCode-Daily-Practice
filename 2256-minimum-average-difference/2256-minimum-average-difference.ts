function minimumAverageDifference(nums: number[]): number {
    const n = nums.length;
    let totalSum = 0;

    // Calculate total sum of the array
    for (const x of nums) totalSum += x;

    let leftSum = 0;
    let minDiff = Infinity;
    let bestIndex = 0;

    for (let i = 0; i < n; i++) {
        leftSum += nums[i]; // Move current element to left sum

        const leftAvg = Math.floor(leftSum / (i + 1)); // Left average
        const rightSum = totalSum - leftSum; // Right sum
        // Right average (0 if right side is empty)
        const rightAvg = (i === n - 1) ? 0 : Math.floor(rightSum / (n - 1 - i));

        const diff = Math.abs(leftAvg - rightAvg); // Absolute difference

        // Strictly less-than ensures we keep the smallest index on ties
        if (diff < minDiff) {
            minDiff = diff;
            bestIndex = i;
        }
    }

    return bestIndex;
}