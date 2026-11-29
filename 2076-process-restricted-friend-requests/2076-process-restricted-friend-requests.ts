function friendRequests(n: number, restrictions: number[][], requests: number[][]): boolean[] {
    const parent = Array.from({ length: n }, (_, i) => i);

    // Path halving find function
    const find = (i: number): number => {
        while (parent[i] !== i) {
            parent[i] = parent[parent[i]]; // path compression
            i = parent[i];
        }
        return i;
    };

    const result: boolean[] = [];
    for (const [a, b] of requests) {
        const u = find(a);
        const v = find(b);

        let ok = true;
        // Check all restrictions
        for (const [x, y] of restrictions) {
            const rx = find(x);
            const ry = find(y);
            if ((rx === u && ry === v) || (rx === v && ry === u)) {
                ok = false;
                break;
            }
        }

        if (ok) {
            parent[v] = u; // Merge groups
        }
        result.push(ok);
    }
    return result;
}