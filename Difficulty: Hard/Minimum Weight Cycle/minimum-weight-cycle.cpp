
class Solution {
public:
    int findMinCycle(vector<vector<vector<int>>>& adj) {
        int n = adj.size(), ans = INT_MAX;

        for (int u = 0; u < n; u++) {
            for (auto &e : adj[u]) {
                int v = e[0], w = e[1];
                if (u > v) continue;

                // Temporarily remove edge u-v
                e[1] = INT_MAX;

                vector<int> dist(n, INT_MAX);
                priority_queue<pair<int,int>,
                    vector<pair<int,int>>,
                    greater<pair<int,int>>> pq;

                dist[u] = 0;
                pq.push({0, u});

                while (!pq.empty()) {
                    auto [d, x] = pq.top();
                    pq.pop();

                    if (d != dist[x]) continue;
                    if (x == v) break;

                    for (auto &a : adj[x]) {
                        int y = a[0], wt = a[1];

                        if (wt == INT_MAX) continue;

                        if (d + wt < dist[y]) {
                            dist[y] = d + wt;
                            pq.push({dist[y], y});
                        }
                    }
                }

                if (dist[v] != INT_MAX)
                    ans = min(ans, dist[v] + w);

                e[1] = w;
            }
        }

        return ans;
    }
};
