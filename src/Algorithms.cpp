#include "Algorithms.h"
#include "MinHeap.h"
#include <algorithm>

namespace Algorithms {

ShortestPathResult dijkstraArray(const Graph& g, int source) {
    int V = g.V;
    ShortestPathResult res;
    res.dist.assign(V, INF);
    res.parent.assign(V, -1);
    std::vector<bool> visited(V, false);

    res.dist[source] = 0;

    for (int i = 0; i < V; ++i) {
        int u = -1;
        long long minDist = INF;

        // Ziyaret edilmemiş en küçük mesafeli düğümü bul: O(V)
        for (int v = 0; v < V; ++v) {
            if (!visited[v] && res.dist[v] < minDist) {
                minDist = res.dist[v];
                u = v;
            }
        }

        if (u == -1) break; // Ulaşılabilir düğüm kalmadı
        visited[u] = true;

        for (const Edge& edge : g.adj[u]) {
            int v = edge.to;
            int w = edge.weight;
            if (!visited[v] && res.dist[u] != INF && res.dist[u] + w < res.dist[v]) {
                res.dist[v] = res.dist[u] + w;
                res.parent[v] = u;
            }
        }
    }

    return res;
}

ShortestPathResult dijkstraHeap(const Graph& g, int source) {
    int V = g.V;
    ShortestPathResult res;
    res.dist.assign(V, INF);
    res.parent.assign(V, -1);
    std::vector<bool> visited(V, false);

    MinHeap pq(V);
    res.dist[source] = 0;
    pq.insert(source, 0);

    while (!pq.isEmpty()) {
        HeapNode curr = pq.extractMin();
        int u = curr.vertex;

        if (visited[u]) continue;
        visited[u] = true;

        for (const Edge& edge : g.adj[u]) {
            int v = edge.to;
            int w = edge.weight;
            if (!visited[v] && res.dist[u] != INF && res.dist[u] + w < res.dist[v]) {
                res.dist[v] = res.dist[u] + w;
                res.parent[v] = u;
                if (pq.contains(v)) {
                    pq.decreaseKey(v, res.dist[v]);
                } else {
                    pq.insert(v, res.dist[v]);
                }
            }
        }
    }

    return res;
}

ShortestPathResult bellmanFord(const Graph& g, int source) {
    int V = g.V;
    ShortestPathResult res;
    res.dist.assign(V, INF);
    res.parent.assign(V, -1);
    res.dist[source] = 0;

    // V - 1 tur boyunca tüm kenarları gevşet: O(VE)
    for (int i = 0; i < V - 1; ++i) {
        for (int u = 0; u < V; ++u) {
            if (res.dist[u] == INF) continue;
            for (const Edge& edge : g.adj[u]) {
                int v = edge.to;
                int w = edge.weight;
                if (res.dist[u] + w < res.dist[v]) {
                    res.dist[v] = res.dist[u] + w;
                    res.parent[v] = u;
                }
            }
        }
    }

    // V. tur: Negatif ağırlıklı çevrim kontrolü
    for (int u = 0; u < V; ++u) {
        if (res.dist[u] == INF) continue;
        for (const Edge& edge : g.adj[u]) {
            int v = edge.to;
            int w = edge.weight;
            if (res.dist[u] + w < res.dist[v]) {
                res.hasNegativeCycle = true;
                return res;
            }
        }
    }

    return res;
}

std::vector<int> reconstructPath(int source, int target, const std::vector<int>& parent) {
    std::vector<int> path;
    for (int curr = target; curr != -1; curr = parent[curr]) {
        path.push_back(curr);
        if (curr == source) break;
    }
    std::reverse(path.begin(), path.end());

    if (path.empty() || path.front() != source) {
        return {}; // Ulaşılamıyor
    }
    return path;
}

} // namespace Algorithms