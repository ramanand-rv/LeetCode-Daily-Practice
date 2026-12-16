function longestSubarray(nums: number[]): number {
    const n = nums.length;
    if (n === 1) return 1;

    // left[i] = length of longest non-decreasing subarray ending at i
    const left = new Array(n).fill(1);
    for (let i = 1; i < n; i++) {
        if (nums[i-1] <= nums[i]) left[i] = left[i-1] + 1;
    }

    // right[i] = length of longest non-decreasing subarray starting at i
    const right = new Array(n).fill(1);
    for (let i = n - 2; i >= 0; i--) {
        if (nums[i] <= nums[i+1]) right[i] = right[i+1] + 1;
    }

    let ans = Math.max(...left); // No change

    for (let i = 0; i < n; i++) {
        const l = i > 0 ? left[i-1] : 0;
        const r = i + 1 < n ? right[i+1] : 0;

        // Change nums[i], extend left only
        ans = Math.max(ans, l + 1);
        // Change nums[i], extend right only
        ans = Math.max(ans, r + 1);

        // Bridge both sides if possible
        if (i > 0 && i + 1 < n && nums[i-1] <= nums[i+1]) {
            ans = Math.max(ans, l + 1 + r);
        }
    }

    return ans;
}