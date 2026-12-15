class Solution:
    def findFarmland(self, land: list[list[int]]) -> list[list[int]]:
        m, n = len(land), len(land[0])
        result = []

        def dfs(r: int, c: int, bounds: list[int]) -> None:
            if r < 0 or r >= m or c < 0 or c >= n or land[r][c] != 1:
                return

            # Mark visited
            land[r][c] = 0

            bounds[0] = min(bounds[0], r)
            bounds[1] = min(bounds[1], c)
            bounds[2] = max(bounds[2], r)
            bounds[3] = max(bounds[3], c)

            dfs(r + 1, c, bounds)
            dfs(r - 1, c, bounds)
            dfs(r, c + 1, bounds)
            dfs(r, c - 1, bounds)

        for r in range(m):
            for c in range(n):
                if land[r][c] == 1:
                    bounds = [r, c, r, c]
                    dfs(r, c, bounds)
                    result.append(bounds)

        return result
