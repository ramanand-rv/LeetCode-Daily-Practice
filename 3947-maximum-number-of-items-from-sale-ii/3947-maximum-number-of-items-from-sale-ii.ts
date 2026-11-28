function maximumSaleItems(items: number[][], budget: number): number {
    const n = items.length;
    const cnt = new Array(n + 1).fill(0);

    // Count how many items have each factor
    for (const it of items) cnt[it[0]]++;

    const mult = new Array(n + 1).fill(0);
    // For each factor f, count all items whose factor is a multiple of f
    for (let f = 1; f <= n; f++) {
        for (let m = f; m <= n; m += f) {
            mult[f] += cnt[m];
        }
    }

    let minP = Infinity;
    const cand: [number, number][] = []; // [price, max_gain]

    for (const it of items) {
        const f = it[0], p = it[1];
        minP = Math.min(minP, p);
        const g = mult[f] - 1; // Max number of free copies we can get
        if (g > 0) {
            cand.push([p, g]);
        }
    }

    // Sort candidates by price ascending
    cand.sort((a, b) => a[0] - b[0]);

    let spent = 0, total = 0;

    for (const [p, g] of cand) {
        if (p > 2 * minP) break;

        // Buy as many as possible within budget, up to the limit g
        const can = Math.min(g, Math.floor((budget - spent) / p));
        total += can * 2;
        spent += can * p;
    }

    // Spend remaining budget on the cheapest item
    total += Math.floor((budget - spent) / minP);

    return total;
}