from collections import defaultdict


class Solution:
    def validArrangement(self, pairs: list[list[int]]) -> list[list[int]]:
        adj = defaultdict(list)
        deg = defaultdict(int)  # out-degree - in-degree

        # Build the graph and track degrees
        for u, v in pairs:
            adj[u].append(v)
            deg[u] += 1
            deg[v] -= 1

        # Find the starting node
        start_node = pairs[0][0]
        for node, degree in deg.items():
            if degree == 1:
                start_node = node
                break

        path = []
        stack = [start_node]

        # Hierholzer's Algorithm
        while stack:
            curr = stack[-1]
            if not adj[curr]:
                # No more outgoing edges, add to path and backtrack
                path.append(stack.pop())
            else:
                # Take an outgoing edge and remove it
                next_node = adj[curr].pop()
                stack.append(next_node)

        # Reconstruct the path (reverse order)
        ans = []
        for i in range(len(path) - 1, 0, -1):
            ans.append([path[i], path[i - 1]])

        return ans
