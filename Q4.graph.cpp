#include <iostream>
#include <vector>
#include <queue>
using namespace std;

typedef pair<int, int> P; 

void prim(int n, vector<vector<P>>& adj) {
    vector<bool> inMST(n, false);
    priority_queue<P, vector<P>, greater<P>> pq;

    pq.push({0, 0});
    int total_weight = 0;

    cout << "Edges in Prim MST:\n";

    while (!pq.empty()) {
        auto [w, node] = pq.top();
        pq.pop();

        if (inMST[node]) continue;
        inMST[node] = true;
        total_weight += w;

        if (w != 0)
            cout << "Picked node " << node << " with weight " << w << endl;

        for (auto [weight, v] : adj[node]) {
            if (!inMST[v])
                pq.push({weight, v});
        }
    }

    cout << "Total Weight: " << total_weight << endl;
}

int main() {
    int n = 5;
    vector<vector<P>> adj(n);

   
    adj[0].push_back({2, 1});
    adj[1].push_back({2, 0});

    adj[0].push_back({3, 3});
    adj[3].push_back({3, 0});

    adj[1].push_back({4, 2});
    adj[2].push_back({4, 1});

    adj[1].push_back({1, 3});
    adj[3].push_back({1, 1});

    adj[2].push_back({5, 4});
    adj[4].push_back({5, 2});

    prim(n, adj);
}
