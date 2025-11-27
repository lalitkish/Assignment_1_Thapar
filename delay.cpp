#include <iostream>
#include <vector>
#include <queue>
#include <utility>
#include <climits>

using namespace std;

int networkDelayTime(vector<vector<int>> &times, int N, int K) {
    vector<vector<pair<int, int>>> adj(N + 1);

    for (size_t i = 0; i < times.size(); i++) {
        int u = times[i][0];
        int v = times[i][1];
        int w = times[i][2];
        adj[u].push_back(make_pair(v, w));
    }

    const int INF = INT_MAX;
    vector<int> dist(N + 1, INF);

    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;

    dist[K] = 0;
    pq.push(make_pair(0, K));

    while (!pq.empty()) {
        pair<int, int> top = pq.top();
        pq.pop();
        int d = top.first;
        int u = top.second;

        if (d > dist[u]) {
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

    int maxTime = 0;
    for (int i = 1; i <= N; i++) {
        if (dist[i] == INF) {
            return -1;
        }
        if (dist[i] > maxTime) {
            maxTime = dist[i];
        }
    }
    return maxTime;
}

int main() {
    int N, E;
    cin >> N >> E;

    vector<vector<int>> times(E, vector<int>(3));
    for (int i = 0; i < E; i++) {
        cin >> times[i][0] >> times[i][1] >> times[i][2];
    }

    int K;
    cin >> K;

    int ans = networkDelayTime(times, N, K);
    cout << ans << endl;

    return 0;
}
