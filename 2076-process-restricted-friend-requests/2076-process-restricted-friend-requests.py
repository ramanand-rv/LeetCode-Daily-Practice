class Solution:
    def friendRequests(
        self, n: int, restrictions: list[list[int]], requests: list[list[int]]
    ) -> list[bool]:
        parent = list(range(n))

        def find(i: int) -> int:
            while parent[i] != i:
                parent[i] = parent[parent[i]]  # path halving
                i = parent[i]
            return i

        result = []
        for a, b in requests:
            u = find(a)
            v = find(b)

            ok = True
            for x, y in restrictions:
                rx = find(x)
                ry = find(y)
                if (rx == u and ry == v) or (rx == v and ry == u):
                    ok = False
                    break

            if ok:
                parent[v] = u  # merge groups
            result.append(ok)

        return result
