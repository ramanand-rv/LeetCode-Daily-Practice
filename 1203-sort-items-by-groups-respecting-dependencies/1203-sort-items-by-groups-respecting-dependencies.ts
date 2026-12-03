function sortItems(n: number, m: number, group: number[], beforeItems: number[][]): number[] {
    // 1. Assign unique group IDs to items without a group
    for (let i = 0; i < n; i++) {
        if (group[i] === -1) {
            group[i] = m + i;
        }
    }

    // 2. Build group dependencies
    const beforeGroups: number[][] = Array.from({ length: m + n }, () => []);
    for (let i = 0; i < n; i++) {
        for (const j of beforeItems[i]) {
            if (group[j] !== group[i]) {
                beforeGroups[group[i]].push(group[j]);
            }
        }
    }

    // 3. Topological sort helper
    const toposort = (before: number[][]): number[] => {
        const size = before.length;
        const after: number[][] = Array.from({ length: size }, () => []);
        const need: number[] = new Array(size).fill(0);
        const ready: number[] = [];

        for (let v = 0; v < size; v++) {
            need[v] = before[v].length;
            for (const u of before[v]) {
                after[u].push(v);
            }
            if (need[v] === 0) {
                ready.push(v);
            }
        }

        // Process queue (ready array grows dynamically)
        for (let k = 0; k < ready.length; k++) {
            const u = ready[k];
            for (const v of after[u]) {
                need[v]--;
                if (need[v] === 0) {
                    ready.push(v);
                }
            }
        }

        // If cycle exists, length will be less than size
        return ready.length === size ? ready : [];
    };

    // 4. Sort items and groups
    const items = toposort(beforeItems);
    const groups = toposort(beforeGroups);

    if (items.length === 0 || groups.length === 0) {
        return [];
    }

    // 5. Rank groups based on topological order
    const rank: number[] = new Array(m + n).fill(0);
    for (let r = 0; r < groups.length; r++) {
        rank[groups[r]] = r;
    }

    // 6. Stable sort items by group rank (Array.sort is stable in modern JS/TS)
    items.sort((a, b) => rank[group[a]] - rank[group[b]]);

    return items;
}