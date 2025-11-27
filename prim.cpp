#include <iostream>
#include <vector>
#include <queue>
#include <climits>
#include <utility>

using namespace std;

int Prim(int V, vector<vector<pair<int, int>>> &adj) {
    vector<bool> inMST(V, false);
    vector<int> key(V, INT_MAX);

    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;

    key[0] = 0;
    pq.push(make_pair(0, 0));
    int total_cost = 0;

    while (!pq.empty()) {
        pair<int, int> top = pq.top();
        pq.pop();
        int w = top.first;
        int u = top.second;

        if (inMST[u]) {
            continue;
        }
        inMST[u] = true;
        total_cost += w;

        for (size_t i = 0; i < adj[u].size(); i++) {
            int v = adj[u][i].first;
            int wt = adj[u][i].second;

            if (!inMST[v] && wt < key[v]) {
                key[v] = wt;
                pq.push(make_pair(key[v], v));
            }
        }
    }

    return total_cost;
}

int main() {
    int V, E;
    cin >> V >> E;

    vector<vector<pair<int, int>>> adj(V);
    for (int i = 0; i < E; i++) {
        int u, v, w;
        cin >> u >> v >> w;
        adj[u].push_back(make_pair(v, w));
        adj[v].push_back(make_pair(u, w)); // undirected
    }

    int cost = Prim(V, adj);
    cout << "Total cost of MST (Prim) = " << cost << endl;

    return 0;
}
