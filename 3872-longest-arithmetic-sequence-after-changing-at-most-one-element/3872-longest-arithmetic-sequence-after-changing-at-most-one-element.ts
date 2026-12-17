function longestArithmetic(nums: number[]): number {
    const n = nums.length;
    const m = n + 1;

    // d[1..n-1] are differences; d[0], d[n] are NaN sentinels
    const d = new Array<number>(m).fill(NaN);
    for (let j = 1; j < n; j++) {
        d[j] = nums[j] - nums[j - 1];
    }

    // left[j] = run of equal differences ending at j
    // right[j] = run of equal differences starting at j
    const left = new Array<number>(m).fill(1);
    const right = new Array<number>(m).fill(1);

    for (let j = 1; j < m; j++) {
        if (d[j] === d[j - 1]) {
            left[j] = left[j - 1] + 1;
        }
    }

    for (let j = m - 2; j >= 0; j--) {
        if (d[j] === d[j + 1]) {
            right[j] = right[j + 1] + 1;
        }
    }

    // Best without bridging
    let maxLeft = 0;
    for (const v of left) maxLeft = Math.max(maxLeft, v);
    let ans = maxLeft + 1;

    // Try replacing nums[j], affecting d[j] and d[j+1]
    for (let j = 1; j < m - 2; j++) {
        const s = d[j] + d[j + 1]; // new difference is s / 2

        // Compare doubled values to avoid division
        const l = 2 * d[j - 1] === s ? left[j - 1] : 0;
        const r = 2 * d[j + 2] === s ? right[j + 2] : 0;

        ans = Math.max(ans, l + 2 + r);
    }

    // ans counts differences; add 1 for elements
    return Math.min(ans, n - 1) + 1;
}