#pragma once
#include "Graph.h"
#include <vector>
#include <climits>

constexpr long long INF = LLONG_MAX;

struct ShortestPathResult {
    std::vector<long long> dist;
    std::vector<int> parent;
    bool hasNegativeCycle = false;
};

namespace Algorithms {
    ShortestPathResult dijkstraArray(const Graph& g, int source);
    ShortestPathResult dijkstraHeap(const Graph& g, int source);
    ShortestPathResult bellmanFord(const Graph& g, int source);

    std::vector<int> reconstructPath(int source, int target, const std::vector<int>& parent);
}