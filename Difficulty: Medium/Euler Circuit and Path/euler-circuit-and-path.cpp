class Solution {
  public:
    int isEulerCircuit(vector<vector<int>>& adj) {
        int n = adj.size();
                vector<bool> visited(n, false);
                stack<int> s;

                // Find the first vertex having at least one edge
                for (int u = 0; u < n; u++) {
                    if (!adj[u].empty()) {
                        s.push(u);
                        break;
                    }
                }

                // DFS to check connectivity
                while (!s.empty()) {
                    int u = s.top();
                    s.pop();

                    if (visited[u]) {
                        continue;
                    }

                    visited[u] = true;

                    for (int v : adj[u]) {
                        s.push(v);
                    }
                }

                // Check if all vertices with edges are connected
                for (int u = 0; u < n; u++) {
                    if (!visited[u] && !adj[u].empty()) {
                        return 0;
                    }
                }

                // Count vertices with odd degree
                int odd_vertices = 0;

                for (int u = 0; u < n; u++) {
                    if (adj[u].size() % 2 == 1) {
                        odd_vertices++;
                    }
                }

                if (odd_vertices == 0) {
                    return 2;  // Euler Circuit
                }
                else if (odd_vertices == 2) {
                    return 1;  // Euler Path
                }
                else {
                    return 0;  // Neither
                }
    }
};