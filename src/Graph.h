#pragma once
#include <vector>

struct Edge {
    int to;
    int weight;
};

class Graph {
public:
    int V;
    int E;
    std::vector<std::vector<Edge>> adj;

    Graph(int vertices);
    void addEdge(int u, int v, int weight);

    // Seyrek (E ≈ 4V) ve yoğun (E ≈ V^2/4) yönlü çizge üretici
    static Graph generateRandom(int V, int targetE, int maxWeight = 100, unsigned int seed = 42);
};