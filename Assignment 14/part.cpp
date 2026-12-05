#include <iostream>
#include <vector>
#include <queue>
#include <climits>

using namespace std;

struct Edge { int u, v, w; };
string names[] = {"DEL", "BOM", "BLR", "HYD"};
vector<pair<int, int>> adj[4];

void addFlight(int u, int v, int w) {
    adj[u].push_back({v, w});
    adj[v].push_back({u, w});
}

void BFS(int start) {
    vector<bool> vis(4, false);
    queue<int> q;
    vis[start] = true; q.push(start);
    cout << "BFS: ";
    while (!q.empty()) {
        int u = q.front(); q.pop();
        cout << names[u] << " ";
        for (auto [v, w] : adj[u])
            if (!vis[v]) { vis[v] = true; q.push(v); }
    }
    cout << "\n";
}

void DFS(int u, vector<bool>& vis) {
    vis[u] = true;
    cout << names[u] << " ";
    for (auto [v, w] : adj[u])
        if (!vis[v]) DFS(v, vis);
}

void dijkstra(int src, int dest) {
    vector<int> dist(4, INT_MAX);
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<>> pq;
    dist[src] = 0; pq.push({0, src});

    while (!pq.empty()) {
        auto [d, u] = pq.top(); pq.pop();
        if (d > dist[u]) continue;
        for (auto [v, w] : adj[u]) {
            if (dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                pq.push({dist[v], v});
            }
        }
    }
    cout << "Shortest Cost (" << names[src] << "->" << names[dest] << "): " << dist[dest] << "\n";
}

void primMST() {
    vector<bool> inMST(4, false);
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<>> pq;
    pq.push({0, 0});
    int totalCost = 0;

    while (!pq.empty()) {
        auto [w, u] = pq.top(); pq.pop();
        if (inMST[u]) continue;
        inMST[u] = true;
        totalCost += w;
        for (auto [v, weight] : adj[u])
            if (!inMST[v]) pq.push({weight, v});
    }
    cout << "Minimum Network Cost (MST): " << totalCost << "\n";
}

void mergeSort(vector<int>& arr, int l, int r) {
    if (l >= r) return;
    int m = l + (r - l) / 2;
    mergeSort(arr, l, m);
    mergeSort(arr, m + 1, r);
    vector<int> temp;
    int i = l, j = m + 1;
    while (i <= m && j <= r) temp.push_back(arr[i] < arr[j] ? arr[i++] : arr[j++]);
    while (i <= m) temp.push_back(arr[i++]);
    while (j <= r) temp.push_back(arr[j++]);
    for (int k = l; k <= r; k++) arr[k] = temp[k - l];
}

int main() {
    addFlight(0, 1, 1150); // DEL - BOM
    addFlight(0, 2, 1750); // DEL - BLR
    addFlight(1, 2, 840);  // BOM - BLR
    addFlight(1, 3, 620);  // BOM - HYD
    addFlight(2, 3, 500);  // BLR - HYD

    BFS(0);
    vector<bool> vis(4, false);
    cout << "DFS: "; DFS(0, vis); cout << "\n";

    dijkstra(0, 3);
    primMST();

    vector<int> costs = {1150, 1750, 840, 620, 500};
    mergeSort(costs, 0, costs.size() - 1);
    cout << "Sorted Costs (Divide & Conquer): ";
    for (int c : costs) cout << c << " ";
    return 0;
}
