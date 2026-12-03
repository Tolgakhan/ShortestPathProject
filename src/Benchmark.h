#pragma once
#include <string>

namespace Benchmark {
    // En az 50 rastgele çizgede 3 algoritmanın sonuçlarını karşılaştırır
    bool runVerificationTests(int numTests = 50);

    // 5 tekrarlı süre ölçümlerini yapar, oranları hesaplar ve CSV'ye yazar
    void runPerformanceBenchmarks(const std::string& outputCsvPath);
}