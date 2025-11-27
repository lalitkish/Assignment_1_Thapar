#include <iostream>
#include <vector>
#include <queue>
#include <utility>
#include <climits>

using namespace std;

vector<int> dijkstra(int V, vector<vector<pair<int, int>>> &adj, int src) {
    const int INF = INT_MAX;
    vector<int> dist(V, INF);

    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;

    dist[src] = 0;
    pq.push(make_pair(0, src));

    while (!pq.empty()) {
        pair<int, int> top = pq.top();
        pq.pop();
        int d = top.first;
        int u = top.second;

        if (d != dist[u]) {
            continue;
        }

        for (size_t i = 0; i < adj[u].size(); i++) {
            int v = adj[u][i].first;
            int w = adj[u][i].second;

            if (dist[u] != INF && dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                pq.push(make_pair(dist[v], v));
            }
        }
    }

    return dist;
}

int main() {
    int V, E;
    cin >> V >> E;

    vector<vector<pair<int, int>>> adj(V);
    for (int i = 0; i < E; i++) {
        int u, v, w;
        cin >> u >> v >> w;
        adj[u].push_back(make_pair(v, w));  // directed
        // For undirected: also add adj[v].push_back(make_pair(u, w));
    }

    int src;
    cin >> src;

    vector<int> dist = dijkstra(V, adj, src);

    cout << "Distances from source " << src << ":\n";
    for (int i = 0; i < V; i++) {
        if (dist[i] == INT_MAX) {
            cout << "INF ";
        } else {
            cout << dist[i] << " ";
        }
    }
    cout << endl;

    return 0;
}
