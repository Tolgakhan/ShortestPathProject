#include "Benchmark.h"
#include "Graph.h"
#include "Algorithms.h"
#include <iostream>
#include <fstream>
#include <iomanip>
#include <chrono>
#include <cmath>
#include <vector>

namespace Benchmark {

bool runVerificationTests(int numTests) {
    std::cout << "=== Otomatik Dogrulama Testi (" << numTests << " Rastgele Cizge) ===\n";
    int passed = 0;

    for (int t = 0; t < numTests; ++t) {
        bool isDense = (t % 2 == 1);
        int V = 30 + (t * 3) % 150; // 30 ile 179 arasında değişen boyutlar
        int targetE = isDense ? (V * V) / 4 : 4 * V;
        int source = t % V;

        Graph g = Graph::generateRandom(V, targetE, 100, 1000 + t);

        auto rArray = Algorithms::dijkstraArray(g, source);
        auto rHeap  = Algorithms::dijkstraHeap(g, source);
        auto rBF    = Algorithms::bellmanFord(g, source);

        if (rArray.dist != rHeap.dist || rHeap.dist != rBF.dist || rBF.hasNegativeCycle) {
            std::cerr << "HATA! Test #" << t + 1
                      << " (V=" << V << ", E=" << g.E
                      << ", Tur=" << (isDense ? "Yogun" : "Seyrek") << ") uyusmadi!\n";
            return false;
        }
        passed++;
    }

    std::cout << "SONUC: " << passed << "/" << numTests << " test BASARIYLA gecti.\n\n";
    return true;
}

void runPerformanceBenchmarks(const std::string& outputCsvPath) {
    std::ofstream out(outputCsvPath);
    if (!out.is_open()) {
        std::cerr << "HATA: " << outputCsvPath << " dosyasi acilamadi! 'results' klasoru var mi?\n";
        return;
    }

    out << "Algorithm,GraphType,V,E,AvgTimeMs,RatioToTheory\n";

    const std::vector<int> vSizes = {100, 500, 1000, 2000, 5000, 10000};
    const std::vector<std::string> graphTypes = {"Sparse", "Dense"};
    const int REPS = 5;

    std::cout << "=== Performans Olcumleri Basliyor (Her deney " << REPS << " tekrar) ===\n";

    for (const std::string& type : graphTypes) {
        bool isDense = (type == "Dense");

        for (int V : vSizes) {
            // Yoğun çizgeler için üst sınır V = 2000
            if (isDense && V > 2000) continue;

            int targetE = isDense ? (V * V) / 4 : 4 * V;
            // Bellman-Ford üst sınırları: seyrek 5000, yoğun 1000
            bool runBF = isDense ? (V <= 1000) : (V <= 5000);

            double totalArrayMs = 0.0;
            double totalHeapMs  = 0.0;
            double totalBFMs    = 0.0;

            std::cout << "Olculuyor -> Tur: " << std::setw(6) << type
                      << " | V: " << std::setw(5) << V
                      << " | E: " << std::setw(7) << targetE << " ... " << std::flush;

            for (int r = 0; r < REPS; ++r) {
                // Çizge üretimi zamanlayıcı dışında yapılır
                Graph g = Graph::generateRandom(V, targetE, 100, 5000 + r);

                // 1. Dizi Tabanlı Dijkstra
                auto t1 = std::chrono::steady_clock::now();
                volatile auto res1 = Algorithms::dijkstraArray(g, 0).dist[V - 1];
                auto t2 = std::chrono::steady_clock::now();
                totalArrayMs += std::chrono::duration<double, std::milli>(t2 - t1).count();
                (void)res1;

                // 2. İkili Yığın Tabanlı Dijkstra
                auto t3 = std::chrono::steady_clock::now();
                volatile auto res2 = Algorithms::dijkstraHeap(g, 0).dist[V - 1];
                auto t4 = std::chrono::steady_clock::now();
                totalHeapMs += std::chrono::duration<double, std::milli>(t4 - t3).count();
                (void)res2;

                // 3. Bellman-Ford (sınırlar dahilindeyse)
                if (runBF) {
                    auto t5 = std::chrono::steady_clock::now();
                    volatile auto res3 = Algorithms::bellmanFord(g, 0).dist[V - 1];
                    auto t6 = std::chrono::steady_clock::now();
                    totalBFMs += std::chrono::duration<double, std::milli>(t6 - t5).count();
                    (void)res3;
                }
            }

            double avgArray = totalArrayMs / REPS;
            double avgHeap  = totalHeapMs / REPS;
            double avgBF    = totalBFMs / REPS;

            double theoryArray = static_cast<double>(V) * V;
            double theoryHeap  = (static_cast<double>(V) + targetE) * std::log2(V);
            double theoryBF    = static_cast<double>(V) * targetE;

            out << std::fixed << std::setprecision(4);
            out << "DijkstraArray," << type << "," << V << "," << targetE << ","
                << avgArray << "," << std::scientific << std::setprecision(4)
                << (avgArray / theoryArray) << "\n";

            out << std::fixed << std::setprecision(4);
            out << "DijkstraHeap," << type << "," << V << "," << targetE << ","
                << avgHeap << "," << std::scientific << std::setprecision(4)
                << (avgHeap / theoryHeap) << "\n";

            if (runBF) {
                out << std::fixed << std::setprecision(4);
                out << "BellmanFord," << type << "," << V << "," << targetE << ","
                    << avgBF << "," << std::scientific << std::setprecision(4)
                    << (avgBF / theoryBF) << "\n";
            }

            std::cout << "Tamamlandi.\n";
        }
    }

    out.close();
    std::cout << "\nTum olcumler '" << outputCsvPath << "' dosyasina kaydedildi.\n";
}

} // namespace Benchmark