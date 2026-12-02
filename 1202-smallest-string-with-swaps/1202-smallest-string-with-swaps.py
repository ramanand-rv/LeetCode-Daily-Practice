class DSU:
    def __init__(self, n):
        self.parent = list(range(n))
        self.rank = [0] * n

    def find(self, x):
        # Path compression
        if self.parent[x] != x:
            self.parent[x] = self.find(self.parent[x])
        return self.parent[x]

    def unite(self, x, y):
        rootX = self.find(x)
        rootY = self.find(y)
        if rootX == rootY:
            return
        # Union by rank
        if self.rank[rootX] < self.rank[rootY]:
            self.parent[rootX] = rootY
        elif self.rank[rootX] > self.rank[rootY]:
            self.parent[rootY] = rootX
        else:
            self.parent[rootY] = rootX
            self.rank[rootX] += 1


class Solution:
    def smallestStringWithSwaps(self, s: str, pairs: list[list[int]]) -> str:
        n = len(s)
        dsu = DSU(n)

        # Connect indices
        for a, b in pairs:
            dsu.unite(a, b)

        root = [0] * n
        groups = [""] * n

        # Group characters by their root
        for i in range(n):
            root[i] = dsu.find(i)
            groups[root[i]] += s[i]

        # Sort each group in descending order
        for i in range(n):
            if groups[i]:
                groups[i] = "".join(sorted(groups[i], reverse=True))

        # Reconstruct the string
        res = list(s)
        for i in range(n):
            r = root[i]
            res[i] = groups[r][-1]  # Get the last character
            groups[r] = groups[r][:-1]  # Remove it

        return "".join(res)
