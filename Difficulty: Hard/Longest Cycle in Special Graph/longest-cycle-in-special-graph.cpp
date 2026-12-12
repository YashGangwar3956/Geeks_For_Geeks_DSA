
class Solution {
  public:
    int longestCycle(vector<vector<int>>& adj) {

        int n = adj.size();

        vector<bool> visited(n, false);
        vector<int> dist(n, -1);

        int ans = -1;

        for(int i = 0; i < n; i++) {

            if(visited[i]) continue;

            int node = i;
            int steps = 0;

            // Traverse the current path
            while(node != -1 && !visited[node]) {

                visited[node] = true;
                dist[node] = steps;

                steps++;

                // Move to the next node
                if(adj[node].empty()) {
                    node = -1;
                }
                else {
                    node = adj[node][0];
                }
            }

            // Check whether we found a cycle
            if(node != -1 && dist[node] != -1) {

                int cycleLength = steps - dist[node];

                ans = max(ans, cycleLength);
            }

            // Reset distances for the next traversal
            node = i;

            while(node != -1 && dist[node] != -1) {

                int next = adj[node].empty() ? -1 : adj[node][0];

                dist[node] = -1;
                node = next;
            }
        }

        return ans;
    }
};
