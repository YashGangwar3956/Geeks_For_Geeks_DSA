
class Solution {
public:

    vector<long long> dijkstra(
        int src,
        vector<vector<vector<int>>> &adj
    ) {
        int V = adj.size();

        vector<long long> dist(V + 1, LLONG_MAX);

        priority_queue<
            pair<long long, int>,
            vector<pair<long long, int>>,
            greater<pair<long long, int>>
        > pq;

        dist[src] = 0;
        pq.push({0, src});

        while (!pq.empty()) {

            auto [d, node] = pq.top();
            pq.pop();

            if (d != dist[node]) continue;

            for (auto &edge : adj[node - 1]) {

                int v = edge[0];
                int w = edge[1];

                if (d + w < dist[v]) {
                    dist[v] = d + w;
                    pq.push({dist[v], v});
                }
            }
        }

        return dist;
    }

    vector<int> shortestPath(
        vector<vector<vector<int>>> &adj,
        int src,
        int dest
    ) {

        int V = adj.size();

        // Shortest distances from source
        vector<long long> distSrc = dijkstra(src, adj);

        if (distSrc[dest] == LLONG_MAX) {
            return {-1};
        }

        // Build reversed graph
        vector<vector<vector<int>>> rev(V);

        for (int u = 0; u < V; u++) {
            for (auto &edge : adj[u]) {
                int v = edge[0];
                int w = edge[1];

                rev[v - 1].push_back({u + 1, w});
            }
        }

        // Shortest distances from destination
        vector<long long> distDest = dijkstra(dest, rev);

        // Sort neighbors to get lexicographically smallest path
        for (int i = 0; i < V; i++) {
            sort(adj[i].begin(), adj[i].end());
        }

        vector<int> path;
        path.push_back(src);

        int node = src;
        long long D = distSrc[dest];

        while (node != dest) {

            bool found = false;

            for (auto &edge : adj[node - 1]) {

                int v = edge[0];
                int w = edge[1];

                if (distSrc[node] + w + distDest[v] == D) {

                    path.push_back(v);
                    node = v;
                    found = true;
                    break;
                }
            }

            if (!found) return {-1};
        }

        return path;
    }
};
