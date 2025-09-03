#include <iostream>
#include <vector>
#include <queue>
#include <limits>
#include <algorithm>
#include <utility>
using namespace std;

struct Edge {
    int to;
    long long w;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M;
    cout << "Enter number of nodes and edges: ";
    cin >> N >> M;

    vector<vector<Edge>> graph(N);
    cout << "Enter edges (u v weight):\n";
    for (int i = 0; i < M; i++) {
        int u, v;
        long long w;
        cin >> u >> v >> w;
        graph[u].push_back({ v, w });
        graph[v].push_back({ u, w });
    }

    int start;
    cout << "Enter start node: ";
    cin >> start;

    const long long INF = 1e18;
    vector<long long> dist(N, INF);
    dist[start] = 0;

    using P = pair<long long, int>;
    priority_queue<P, vector<P>, greater<P>> pq;
    pq.push({ 0, start });

    while (!pq.empty()) {
        auto [d, u] = pq.top();
        pq.pop();

        if (d != dist[u]) continue;

        for (auto& e : graph[u]) {
            if (dist[e.to] > dist[u] + e.w) {
                dist[e.to] = dist[u] + e.w;
                pq.push({ dist[e.to], e.to });
            }
        }
    }

    cout << "\nShortest distances from node " << start << ":\n";
    for (int i = 0; i < N; i++) {
        if (dist[i] == INF)
            cout << i << ": unreachable\n";
        else
            cout << i << ": " << dist[i] << "\n";
    }
}
