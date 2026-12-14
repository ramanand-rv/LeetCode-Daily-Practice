function countPyramids(grid: number[][]): number {
    function countUpDown(isInv: boolean): number {
        const rows = grid.length, cols = grid[0].length;
        const start = isInv ? 0 : rows - 1;
        const end = isInv ? rows : -1;
        const step = isInv ? 1 : -1;

        let cur = new Array(cols).fill(0);
        let pre = new Array(cols).fill(0);
        let res = 0;

        for (let r = start; r !== end; r += step) {
            for (let c = 0; c < cols; c++) {
                if (grid[r][c] === 0) {
                    cur[c] = 0;
                } else if (c === 0 || c === cols - 1) {
                    cur[c] = 1; // Edge
                } else {
                    cur[c] = Math.min(pre[c - 1], pre[c], pre[c + 1]) + 1;
                }
                if (cur[c] > 1) res += cur[c] - 1;
            }
            [cur, pre] = [pre, cur]; // Swap arrays
        }
        return res;
    }

    return countUpDown(false) + countUpDown(true);
}