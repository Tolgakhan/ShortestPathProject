#include "Graph.h"
#include <random>
#include <unordered_set>

Graph::Graph(int vertices) : V(vertices), E(0), adj(vertices) {}

void Graph::addEdge(int u, int v, int weight) {
    adj[u].push_back({v, weight});
    E++;
}

Graph Graph::generateRandom(int V, int targetE, int maxWeight, unsigned int seed) {
    Graph g(V);
    std::mt19937 rng(seed);
    std::uniform_int_distribution<int> nodeDist(0, V - 1);
    std::uniform_int_distribution<int> weightDist(1, maxWeight);

    // Aynı (u, v) kenarının iki kez eklenmesini önlemek için
    std::unordered_set<long long> existingEdges;
    existingEdges.reserve(targetE * 2);

    auto encode = [V](int u, int v) -> long long {
        return static_cast<long long>(u) * V + v;
    };

    // 1. Temel bağlantılılık: 0 -> 1 -> 2 -> ... -> V-1
    for (int i = 0; i < V - 1 && g.E < targetE; ++i) {
        int w = weightDist(rng);
        g.addEdge(i, i + 1, w);
        existingEdges.insert(encode(i, i + 1));
    }

    // 2. Kalan kenarları rastgele ekle
    while (g.E < targetE) {
        int u = nodeDist(rng);
        int v = nodeDist(rng);
        if (u == v) continue; // Kendi kendine döngü (self-loop) yok

        long long key = encode(u, v);
        if (existingEdges.find(key) == existingEdges.end()) {
            existingEdges.insert(key);
            g.addEdge(u, v, weightDist(rng));
        }
    }

    return g;
}