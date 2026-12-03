#include "CampusApp.h"
#include "Graph.h"
#include "Algorithms.h"
#include <iostream>
#include <vector>
#include <string>
#include <chrono>
#include <iomanip>

namespace CampusApp {

static Graph buildCampusGraph(std::vector<std::string>& locations) {
    locations = {
        "Mimar Sinan Metro Duragi", // 0
        "Ana Kapi (Giris)",         // 1
        "Otopark 1",                // 2
        "Rektorluk",                // 3
        "Ogrenci Isleri",           // 4
        "A Blok",                   // 5
        "B Blok",                   // 6
        "C Blok",                   // 7
        "D Blok",                   // 8
        "E Blok",                   // 9
        "F Blok",                   // 10
        "G Blok (Bilgisayar Muh.)", // 11
        "Kutuphane",                // 12
        "Yemekhane",                // 13
        "Merkezi Laboratuvar",      // 14
        "Konferans Salonu",         // 15
        "Kantin / Kafe",            // 16
        "Spor Salonu",              // 17
        "Otopark 2",                // 18
        "Arka Kapi (Yildirim Yonu)" // 19
    };

    Graph campus(static_cast<int>(locations.size()));

    auto addBidirectional = [&](int u, int v, int distMeter) {
        campus.addEdge(u, v, distMeter);
        campus.addEdge(v, u, distMeter);
    };

    // 20 çift yönlü (40 yönlü kenar)
    addBidirectional(0, 1, 220);
    addBidirectional(1, 2, 90);
    addBidirectional(1, 3, 140);
    addBidirectional(1, 5, 160);
    addBidirectional(2, 5, 110);
    addBidirectional(3, 4, 80);
    addBidirectional(4, 6, 120);
    addBidirectional(5, 6, 95);
    addBidirectional(5, 16, 130);
    addBidirectional(6, 7, 100);
    addBidirectional(6, 12, 150);
    addBidirectional(7, 8, 110);
    addBidirectional(7, 13, 140);
    addBidirectional(8, 9, 105);
    addBidirectional(9, 10, 115);
    addBidirectional(10, 11, 90);
    addBidirectional(11, 14, 130);
    addBidirectional(12, 13, 85);
    addBidirectional(13, 17, 190);
    addBidirectional(14, 18, 160);

    // 6 tek yönlü kestirme
    campus.addEdge(16, 12, 95);
    campus.addEdge(12, 15, 120);
    campus.addEdge(15, 11, 145);
    campus.addEdge(17, 18, 130);
    campus.addEdge(18, 19, 175);
    campus.addEdge(11, 19, 210);

    return campus;
}

void runDemo() {
    std::vector<std::string> locations;
    Graph campus = buildCampusGraph(locations);

    std::cout << "=== BTU Mimar Sinan Yerleskesi Yol Agi Uygulamasi ===\n";
    std::cout << "Dugum Sayisi (V): " << campus.V << " | Yonlu Kenar Sayisi (E): " << campus.E << "\n\n";

    std::vector<std::pair<int, int>> queries = {
        {0, 11},
        {1, 17},
        {2, 19}
    };

    for (size_t i = 0; i < queries.size(); ++i) {
        int src = queries[i].first;
        int dst = queries[i].second;

        auto res = Algorithms::dijkstraHeap(campus, src);
        auto path = Algorithms::reconstructPath(src, dst, res.parent);

        std::cout << "Sorgu " << (i + 1) << ": " << locations[src]
                  << "  --->  " << locations[dst] << "\n";

        if (path.empty()) {
            std::cout << "  Ulasilabilir bir yol bulunamadi.\n\n";
            continue;
        }

        std::cout << "  En Kisa Yol: ";
        for (size_t j = 0; j < path.size(); ++j) {
            std::cout << locations[path[j]];
            if (j + 1 < path.size()) std::cout << " -> ";
        }
        std::cout << "\n  Toplam Mesafe: " << res.dist[dst] << " metre\n\n";
    }
}

void printGraphJson() {
    std::vector<std::string> locations;
    Graph campus = buildCampusGraph(locations);

    std::cout << "{\"V\":" << campus.V << ",\"E\":" << campus.E << ",\"nodes\":[";
    for (size_t i = 0; i < locations.size(); ++i) {
        std::cout << "{\"id\":" << i << ",\"name\":\"" << locations[i] << "\"}";
        if (i + 1 < locations.size()) std::cout << ",";
    }
    std::cout << "],\"edges\":[";

    bool first = true;
    for (int u = 0; u < campus.V; ++u) {
        for (const Edge& e : campus.adj[u]) {
            if (!first) std::cout << ",";
            std::cout << "{\"from\":" << u << ",\"to\":" << e.to << ",\"weight\":" << e.weight << "}";
            first = false;
        }
    }
    std::cout << "]}\n";
}

void runQueryJson(int src, int dst, const std::string& alg) {
    std::vector<std::string> locations;
    Graph campus = buildCampusGraph(locations);

    if (src < 0 || src >= campus.V || dst < 0 || dst >= campus.V) {
        std::cout << "{\"error\":\"Gecersiz dugum indeksi\"}\n";
        return;
    }

    ShortestPathResult res;
    std::string algLabel;

    auto t1 = std::chrono::steady_clock::now();
    if (alg == "array") {
        res = Algorithms::dijkstraArray(campus, src);
        algLabel = "Dijkstra (Array - O(V^2))";
    } else if (alg == "bellman") {
        res = Algorithms::bellmanFord(campus, src);
        algLabel = "Bellman-Ford (O(VE))";
    } else {
        res = Algorithms::dijkstraHeap(campus, src);
        algLabel = "Dijkstra (MinHeap - O((V+E) log V))";
    }
    auto t2 = std::chrono::steady_clock::now();
    double elapsedUs = std::chrono::duration<double, std::micro>(t2 - t1).count();

    auto path = Algorithms::reconstructPath(src, dst, res.parent);
    bool reachable = !path.empty() && res.dist[dst] != INF;

    std::cout << "{\"algorithm\":\"" << algLabel << "\","
              << "\"src\":" << src << ",\"dst\":" << dst << ","
              << "\"reachable\":" << (reachable ? "true" : "false") << ","
              << "\"distance\":" << (reachable ? res.dist[dst] : -1) << ","
              << "\"time_us\":" << std::fixed << std::setprecision(2) << elapsedUs << ","
              << "\"path\":[";
    for (size_t i = 0; i < path.size(); ++i) {
        std::cout << path[i];
        if (i + 1 < path.size()) std::cout << ",";
    }
    std::cout << "]}\n";
}

} // namespace CampusApp