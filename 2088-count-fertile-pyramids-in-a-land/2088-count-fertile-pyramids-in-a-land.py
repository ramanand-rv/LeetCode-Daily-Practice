class Solution:
    def countPyramids(self, grid: list[list[int]]) -> int:
        def count_up_down(is_inv: bool) -> int:
            rows, cols = len(grid), len(grid[0])
            start = 0 if is_inv else rows - 1
            end = rows if is_inv else -1
            step = 1 if is_inv else -1

            cur = [0] * cols
            pre = [0] * cols
            res = 0

            for r in range(start, end, step):
                for c in range(cols):
                    if grid[r][c] == 0:
                        cur[c] = 0
                    elif c == 0 or c == cols - 1:
                        cur[c] = 1  # Edge
                    else:
                        cur[c] = min(pre[c - 1], pre[c], pre[c + 1]) + 1
                    if cur[c] > 1:
                        res += cur[c] - 1
                cur, pre = pre, cur  # Swap
            return res

        return count_up_down(False) + count_up_down(True)
