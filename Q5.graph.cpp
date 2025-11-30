#include <iostream>
#include <vector>
#include <queue>
using namespace std;

typedef pair<int, int> P; 

void dijkstra(int start, vector<vector<P>>& adj) {
    int n = adj.size();
    vector<int> dist(n, 1e9);
    dist[start] = 0;

    priority_queue<P, vector<P>, greater<P>> pq;
    pq.push({0, start});

    while (!pq.empty()) {
        auto [d, node] = pq.top();
        pq.pop();

        if (d > dist[node]) continue;

        for (auto [weight, next] : adj[node]) {
            if (dist[node] + weight < dist[next]) {
                dist[next] = dist[node] + weight;
                pq.push({dist[next], next});
            }
        }
    }

    cout << "Shortest distances from " << start << ":\n";
    for (int i = 0; i < n; i++)
        cout << "Node " << i << " → Distance " << dist[i] << endl;
}

int main() {
    int n = 5;
    vector<vector<P>> adj(n);

    adj[0].push_back({10, 1});
    adj[0].push_back({3, 2});

    adj[1].push_back({2, 2});
    adj[1].push_back({4, 3});

    adj[2].push_back({1, 1});
    adj[2].push_back({8, 3});
    adj[2].push_back({2, 4});

    adj[3].push_back({7, 4});

    adj[4].push_back({9, 3});

    dijkstra(0, adj);
}
