#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

class DSU {
public:
    vector<int> parent;
    vector<int> rnk;

    DSU(int n) {
        parent.resize(n);
        rnk.resize(n, 0);
        for (int i = 0; i < n; i++) {
            parent[i] = i;
        }
    }

    int find(int x) {
        if (parent[x] != x) {
            parent[x] = find(parent[x]);
        }
        return parent[x];
    }

    void unite(int x, int y) {
        x = find(x);
        y = find(y);
        if (x != y) {
            if (rnk[x] < rnk[y]) {
                swap(x, y);
            }
            parent[y] = x;
            if (rnk[x] == rnk[y]) {
                rnk[x]++;
            }
        }
    }
};

struct Edge {
    int u;
    int v;
    int w;
};

bool cmp(const Edge &a, const Edge &b) {
    return a.w < b.w;
}

int Kruskal(int V, vector<Edge> &edges) {
    DSU dsu(V);
    sort(edges.begin(), edges.end(), cmp);

    int mst_cost = 0;
    cout << "Edges in MST:\n";

    for (size_t i = 0; i < edges.size(); i++) {
        Edge e = edges[i];
        if (dsu.find(e.u) != dsu.find(e.v)) {
            dsu.unite(e.u, e.v);
            mst_cost += e.w;
            cout << e.u << " -- " << e.v << " (weight = " << e.w << ")\n";
        }
    }
    return mst_cost;
}

int main() {
    int V, E;
    cin >> V >> E;

    vector<Edge> edges(E);
    for (int i = 0; i < E; i++) {
        cin >> edges[i].u >> edges[i].v >> edges[i].w;
    }

    int cost = Kruskal(V, edges);
    cout << "Total cost of MST = " << cost << endl;

    return 0;
}
