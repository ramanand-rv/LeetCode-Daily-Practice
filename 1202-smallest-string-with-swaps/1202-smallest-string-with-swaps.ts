class DSU {
    parent: number[];
    rank: number[];

    constructor(n: number) {
        this.parent = Array.from({ length: n }, (_, i) => i);
        this.rank = new Array(n).fill(0);
    }

    find(x: number): number {
        // Path compression
        if (this.parent[x] !== x) {
            this.parent[x] = this.find(this.parent[x]);
        }
        return this.parent[x];
    }

    unite(x: number, y: number): void {
        const rootX = this.find(x);
        const rootY = this.find(y);
        if (rootX === rootY) return;

        // Union by rank
        if (this.rank[rootX] < this.rank[rootY]) {
            this.parent[rootX] = rootY;
        } else if (this.rank[rootX] > this.rank[rootY]) {
            this.parent[rootY] = rootX;
        } else {
            this.parent[rootY] = rootX;
            this.rank[rootX]++;
        }
    }
}

function smallestStringWithSwaps(s: string, pairs: number[][]): string {
    const n = s.length;
    const dsu = new DSU(n);

    // Connect indices
    for (const [a, b] of pairs) {
        dsu.unite(a, b);
    }

    const root = new Array(n);
    const groups = new Array(n).fill('');

    // Group characters by their root
    for (let i = 0; i < n; i++) {
        root[i] = dsu.find(i);
        groups[root[i]] += s[i];
    }

    // Sort each group in descending order
    for (let i = 0; i < n; i++) {
        if (groups[i].length > 0) {
            groups[i] = groups[i].split('').sort((a, b) => b.localeCompare(a)).join('');
        }
    }

    // Reconstruct the string
    const res = new Array(n);
    for (let i = 0; i < n; i++) {
        const r = root[i];
        res[i] = groups[r].slice(-1); // Get the last character (smallest)
        groups[r] = groups[r].slice(0, -1); // Remove it
    }

    return res.join('');
}