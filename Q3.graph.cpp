#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

struct Edge {
    int u, v, w;
};

bool comp(Edge a, Edge b) {
    return a.w < b.w;
}


vector<int> parent, rankv;

int findSet(int v) {
    if (v == parent[v]) return v;
    return parent[v] = findSet(parent[v]);
}

void unionSets(int a, int b) {
    a = findSet(a);
    b = findSet(b);
    if (a != b) {
        if (rankv[a] < rankv[b]) swap(a, b);
        parent[b] = a;
        if (rankv[a] == rankv[b]) rankv[a]++;
    }
}

int main() {
    int n = 4; 
    vector<Edge> edges = {
        {0, 1, 10},
        {0, 2, 6},
        {0, 3, 5},
        {1, 3, 15},
        {2, 3, 4}
    };

    sort(edges.begin(), edges.end(), comp);

    parent.resize(n);
    rankv.resize(n, 0);
    for (int i = 0; i < n; i++) parent[i] = i;

    int mst_weight = 0;
    cout << "Edges in Kruskal MST:\n";

    for (Edge e : edges) {
        if (findSet(e.u) != findSet(e.v)) {
            cout << e.u << " - " << e.v << " (weight " << e.w << ")\n";
            mst_weight += e.w;
            unionSets(e.u, e.v);
        }
    }

    cout << "Total Weight: " << mst_weight << endl;
}
