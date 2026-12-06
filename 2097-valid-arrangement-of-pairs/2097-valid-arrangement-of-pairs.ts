function validArrangement(pairs: number[][]): number[][] {
    const adj = new Map<number, number[]>();
    const deg = new Map<number, number>(); // out-degree - in-degree

    // Build the graph and track degrees
    for (const [u, v] of pairs) {
        if (!adj.has(u)) adj.set(u, []);
        adj.get(u)!.push(v);

        deg.set(u, (deg.get(u) || 0) + 1);
        deg.set(v, (deg.get(v) || 0) - 1);
    }

    // Find the starting node
    let startNode = pairs[0][0];
    for (const [node, degree] of deg.entries()) {
        if (degree === 1) {
            startNode = node;
            break;
        }
    }

    const path: number[] = [];
    const stack: number[] = [startNode];

    // Hierholzer's Algorithm
    while (stack.length > 0) {
        const curr = stack[stack.length - 1];
        const neighbors = adj.get(curr);

        if (!neighbors || neighbors.length === 0) {
            // No more outgoing edges, add to path and backtrack
            path.push(stack.pop()!);
        } else {
            // Take an outgoing edge and remove it
            const nextNode = neighbors.pop()!;
            stack.push(nextNode);
        }
    }

    // Reconstruct the path (reverse order)
    const ans: number[][] = [];
    for (let i = path.length - 1; i > 0; i--) {
        ans.push([path[i], path[i - 1]]);
    }

    return ans;
}