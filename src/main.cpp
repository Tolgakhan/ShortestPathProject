#include <iostream>
#include <string>
#include "Benchmark.h"
#include "CampusApp.h"

int main(int argc, char* argv[]) {
    // Web arayüzü / CLI için komut satırı modları
    if (argc > 1) {
        std::string cmd = argv[1];
        if (cmd == "--campus-graph") {
            CampusApp::printGraphJson();
            return 0;
        } else if (cmd == "--campus-query" && argc >= 5) {
            int src = std::stoi(argv[2]);
            int dst = std::stoi(argv[3]);
            std::string alg = argv[4];
            CampusApp::runQueryJson(src, dst, alg);
            return 0;
        } else if (cmd == "--verify") {
            Benchmark::runVerificationTests(50);
            return 0;
        } else if (cmd == "--benchmark") {
            Benchmark::runPerformanceBenchmarks("results/benchmark_results.csv");
            return 0;
        }
    }

    // Varsayılan etkileşimli konsol menüsü
    int choice = -1;
    while (choice != 0) {
        std::cout << "=========================================\n";
        std::cout << "  EN KISA YOL ALGORITMALARI PROJESI\n";
        std::cout << "=========================================\n";
        std::cout << "1 - Otomatik Dogrulama Testi (50+ Cizge)\n";
        std::cout << "2 - Performans Benchmark (CSV Uret)\n";
        std::cout << "3 - Kampus Yol Agi Uygulamasi (20V, 46E)\n";
        std::cout << "0 - Cikis\n";
        std::cout << "Seciminiz: ";
        std::cin >> choice;
        std::cout << "\n";

        if (choice == 1) {
            Benchmark::runVerificationTests(50);
        } else if (choice == 2) {
            Benchmark::runPerformanceBenchmarks("results/benchmark_results.csv");
        } else if (choice == 3) {
            CampusApp::runDemo();
        } else if (choice != 0) {
            std::cout << "Gecersiz secim!\n\n";
        }
    }
    return 0;
}