function subArrayRanges(nums: number[]): number {
    let ans = 0;
    const n = nums.length;

    // Fix each starting index i and expand to the right
    for (let i = 0; i < n; i++) {
        let lo = nums[i];
        let hi = nums[i];
        // Expand subarray ending at each position
        for (let j = i + 1; j < n; j++) {
            lo = Math.min(lo, nums[j]);
            hi = Math.max(hi, nums[j]);
            ans += hi - lo; 
        }
    }

    return ans;
}