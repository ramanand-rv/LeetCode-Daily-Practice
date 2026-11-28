class Solution:
    def maximumSaleItems(self, items: list[list[int]], budget: int) -> int:
        n = len(items)
        cnt = [0] * (n + 1)

        # Count how many items have each factor
        for f, p in items:
            cnt[f] += 1

        mult = [0] * (n + 1)
        # For each factor f, count all items whose factor is a multiple of f
        for f in range(1, n + 1):
            for m in range(f, n + 1, f):
                mult[f] += cnt[m]

        minP = float("inf")
        cand = []  # (price, max_gain)

        for f, p in items:
            minP = min(minP, p)
            g = mult[f] - 1
            if g > 0:
                cand.append((p, g))

        # Sort candidates by price ascending
        cand.sort()

        spent = 0
        total = 0

        for p, g in cand:
            if p > 2 * minP:
                break

            # Buy as many as possible within budget, up to the limit g
            can = min(g, (budget - spent) // p)
            total += can * 2
            spent += can * p

        # Spend remaining budget on the cheapest item
        total += (budget - spent) // minP

        return total
