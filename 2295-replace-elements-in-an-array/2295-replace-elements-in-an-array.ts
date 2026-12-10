function arrayChange(nums: number[], operations: number[][]): number[] {
    const tbl: Map<number, number> = new Map();

    // Process operations in reverse: tbl[x] = what x finally becomes
    for (let i = operations.length - 1; i >= 0; i--) {
        const from = operations[i][0];
        const to = operations[i][1];
        // If 'to' is already mapped, it will change later, so from maps to that final value
        if (tbl.has(to)) {
            tbl.set(from, tbl.get(to)!);
        } else {
            tbl.set(from, to);
        }
    }

    // Apply final mapping to nums
    for (let i = 0; i < nums.length; i++) {
        if (tbl.has(nums[i])) {
            nums[i] = tbl.get(nums[i])!;
        }
    }

    return nums;
}