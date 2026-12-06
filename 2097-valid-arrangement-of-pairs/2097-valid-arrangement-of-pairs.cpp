class Solution {
public:
    vector<vector<int>> validArrangement(vector<vector<int>>& pairs) {
        unordered_map<int, vector<int>> adj;
        unordered_map<int, int> deg; // out-degree - in-degree

        // Build the graph and track degrees
        for (const auto& pair : pairs) {
            adj[pair[0]].push_back(pair[1]);
            deg[pair[0]]++;
            deg[pair[1]]--;
        }

        // Find the starting node for the Eulerian path
        int start_node = pairs[0][0];
        for (const auto& [node, degree] : deg) {
            if (degree == 1) { // Node has one more outgoing edge than incoming
                start_node = node;
                break;
            }
        }

        vector<int> path;
        stack<int> node_stack;
        node_stack.push(start_node);

        // Hierholzer's Algorithm (iterative)
        while (!node_stack.empty()) {
            auto& curr_node = adj[node_stack.top()];
            if (curr_node.empty()) {
                // No more outgoing edges, add to path and backtrack
                path.push_back(node_stack.top());
                node_stack.pop();
            } else {
                // Take an outgoing edge and remove it from the graph
                int next_node = curr_node.back();
                node_stack.push(next_node);
                curr_node.pop_back();
            }
        }

        // Reconstruct the path (it's in reverse order)
        vector<vector<int>> ans;
        int path_size = path.size();
        ans.reserve(path_size - 1);
        for (int i = path_size - 1; i > 0; i--) {
            ans.push_back({path[i], path[i - 1]});
        }

        return ans;
    }
};