function findFarmland(land: number[][]): number[][] {
    const m = land.length;
    const n = land[0].length;
    const result: number[][] = [];

    const dfs = (r: number, c: number, bounds: number[]): void => {
        // Stop if out of bounds or not farmland
        if (r < 0 || r >= m || c < 0 || c >= n || land[r][c] !== 1)
            return;

        // Mark visited
        land[r][c] = 0;

        bounds[0] = Math.min(bounds[0], r);
        bounds[1] = Math.min(bounds[1], c);
        bounds[2] = Math.max(bounds[2], r);
        bounds[3] = Math.max(bounds[3], c);

        dfs(r + 1, c, bounds);
        dfs(r - 1, c, bounds);
        dfs(r, c + 1, bounds);
        dfs(r, c - 1, bounds);
    };

    for (let r = 0; r < m; r++) {
        for (let c = 0; c < n; c++) {
            if (land[r][c] === 1) {
                const bounds = [r, c, r, c];
                dfs(r, c, bounds);
                result.push(bounds);
            }
        }
    }
    return result;
}