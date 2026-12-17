
class Solution {
  public:
    bool dfs(int node, int parent, vector<vector<int>>& adj,
             vector<int>& vis) {

        vis[node] = 1;

        for (auto nbr : adj[node]) {
            if (!vis[nbr]) {
                if (dfs(nbr, node, adj, vis))
                    return true;
            }
            else if (nbr != parent) {
                return true; // Cycle detected
            }
        }

        return false;
    }

    bool isTree(int V, vector<vector<int>> &edges) {

        vector<vector<int>> adj(V);

        for (auto &e : edges) {
            int u = e[0];
            int v = e[1];

            adj[u].push_back(v);
            adj[v].push_back(u);
        }

        vector<int> vis(V, 0);

        // Check for cycle
        if (dfs(0, -1, adj, vis))
            return false;

        // Check connectivity
        for (int i = 0; i < V; i++) {
            if (!vis[i])
                return false;
        }

        return true;
    }
};
