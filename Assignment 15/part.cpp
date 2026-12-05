#include <iostream>
#include <vector>
#include <queue>
using namespace std;

typedef pair<int, int> pii;
const int INF = 1e9;

class CourierGraph {
    int V;
    vector<vector<pii>> adj;

public:
    CourierGraph(int vertices) : V(vertices), adj(vertices) {}

    void addRoute(int u, int v, int cost) {
        adj[u].push_back({v, cost});
        adj[v].push_back({u, cost});
    }

    void findReachable(int start) {
        vector<bool> visited(V, false);
        queue<int> q;
        visited[start] = true;
        q.push(start);

        cout << "Reachable locations from " << start << ": ";
        while (!q.empty()) {
            int u = q.front(); q.pop();
            cout << u << " ";
            for (auto& edge : adj[u]) {
                if (!visited[edge.first]) {
                    visited[edge.first] = true;
                    q.push(edge.first);
                }
            }
        }
        cout << "\n";
    }

    void shortestRoute(int src) {
        vector<int> dist(V, INF);
        priority_queue<pii, vector<pii>, greater<pii>> pq;
        dist[src] = 0;
        pq.push({0, src});

        while (!pq.empty()) {
            int d = pq.top().first, u = pq.top().second;
            pq.pop();
            if (d > dist[u]) continue;

            for (auto& edge : adj[u]) {
                int v = edge.first, w = edge.second;
                if (dist[u] + w < dist[v]) {
                    dist[v] = dist[u] + w;
                    pq.push({dist[v], v});
                }
            }
        }

        cout << "Shortest distances from " << src << ":\n";
        for (int i = 0; i < V; i++)
            cout << " -> To " << i << ": " << (dist[i] == INF ? -1 : dist[i]) << "\n";
    }

    void minCostNetwork() {
        vector<int> key(V, INF);
        vector<bool> inMST(V, false);
        priority_queue<pii, vector<pii>, greater<pii>> pq;
        key[0] = 0;
        pq.push({0, 0});
        int totalCost = 0;

        while (!pq.empty()) {
            int w = pq.top().first, u = pq.top().second;
            pq.pop();
            if (inMST[u]) continue;

            inMST[u] = true;
            totalCost += w;

            for (auto& edge : adj[u]) {
                int v = edge.first, weight = edge.second;
                if (!inMST[v] && weight < key[v]) {
                    key[v] = weight;
                    pq.push({key[v], v});
                }
            }
        }
        cout << "Minimum-cost network total cost: " << totalCost << "\n";
    }
};

int main() {
    CourierGraph g(5); 

    g.addRoute(0, 1, 4);
    g.addRoute(0, 2, 2);
    g.addRoute(1, 2, 1);
    g.addRoute(1, 3, 5);
    g.addRoute(2, 3, 8);
    g.addRoute(3, 4, 3);

    g.findReachable(0);
    g.shortestRoute(0);
    g.minCostNetwork();

    return 0;
}

