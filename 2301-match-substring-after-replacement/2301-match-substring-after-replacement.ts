function matchReplacement(s: string, sub: string, mappings: string[][]): boolean {
    // Create a 128x128 boolean matrix for character mappings
    const canMap: boolean[][] = Array.from({ length: 128 }, () => new Array(128).fill(false));

    // Self-mappings are always allowed
    for (let c = 0; c < 128; c++) {
        canMap[c][c] = true;
    }

    // Apply given mappings
    for (const [a, b] of mappings) {
        canMap[a.charCodeAt(0)][b.charCodeAt(0)] = true;
    }

    const n = s.length;
    const m = sub.length;

    // Slide a window of size m over s
    for (let i = 0; i <= n - m; i++) {
        let j = 0;
        // Check if sub can map to the current window s[i ... i + m - 1]
        while (j < m && canMap[sub.charCodeAt(j)][s.charCodeAt(i + j)]) {
            j++;
        }
        if (j === m) return true; // Entire substring matched
    }

    return false;
}