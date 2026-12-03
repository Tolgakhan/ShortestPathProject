# Single-Source Shortest Path Engine & Visualizer

![C++17](https://img.shields.io/badge/C%2B%2B-17-blue.svg)
![Python](https://img.shields.io/badge/Python-3.x-yellow.svg)
![Dependencies](https://img.shields.io/badge/Dependencies-Zero-brightgreen.svg)

Tek kaynaktan en kısa yol (Single-Source Shortest Path) algoritmalarının **sıfırdan C++17 ile gerçeklenmesi**, kuramsal ve deneysel performans analizi, gerçek hayat yerleşke yol ağı uygulaması ve **sıfır bağımlılıklı (zero-dependency) web arayüzü**.

---

## Özellikler

* **Özel Veri Yapıları (`std::priority_queue` kullanılmadan):**
  * Komşuluk listesi tabanlı yönlü/ağırlıklı `Graph` sınıfı ve seyrek/yoğun rastgele çizge üreteci.
  * $O(\log V)$ karmaşıklığında `insert`, `extractMin` ve indeks takipli (`pos[]`) `decreaseKey` destekleyen özel ikili yığın (**`MinHeap`**).
* **Üç Farklı En Kısa Yol Algoritması:**
  * Dizi Tabanlı Dijkstra — $O(V^2)$
  * İkili Yığın Tabanlı Dijkstra — $O((V + E)\log V)$
  * Bellman-Ford (Negatif ağırlık ve negatif çevrim tespiti dahil) — $O(VE)$
* **Doğrulama ve Performans Ölçümü:**
  * 50+ rastgele seyrek ve yoğun çizgede 3 algoritmanın sonuçlarını karşılaştıran otomatik doğrulama testi.
  * Her $(V, E)$ boyutu için 5 tekrarlı, çizge üretiminin zamanlayıcı dışında tutulduğu hassas (`std::chrono::steady_clock`) benchmark ve CSV dışa aktarımı.
* **Gerçek Hayat Uygulaması:**
  * **BTÜ Mimar Sinan Yerleşkesi** için 20 düğüm ve 46 yönlü kenardan oluşan gerçekçi yürüyüş ağı.
* **Etkileşimli Web Arayüzü:**
  * Harici paket (`pip install` vb.) gerektirmeyen yerel Python sunucusu (`http.server`) üzerinden C++ çekirdek motoruyla haberleşen etkileşimli SVG harita ve benchmark paneli.

---

## Proje Yapısı

```text
ShortestPathProject/
├── src/
│   ├── Graph.h / Graph.cpp          # Komşuluk listesi ve rastgele çizge üreteci
│   ├── MinHeap.h / MinHeap.cpp      # Özel ikili yığın (decreaseKey destekli)
│   ├── Algorithms.h / Algorithms.cpp# Dijkstra (Array/Heap), Bellman-Ford, yol bulma
│   ├── Benchmark.h / Benchmark.cpp  # 50+ doğrulama testi ve 5 tekrarlı süre ölçümü
│   ├── CampusApp.h / CampusApp.cpp  # 20 düğüm, 46 kenar yerleşke yol ağı ve JSON CLI
│   └── main.cpp                     # Konsol menüsü ve CLI giriş noktası
├── ui/
│   └── index.html                   # Etkileşimli harita ve performans arayüzü
├── results/
│   ├── benchmark_results.csv        # Deneysel ölçüm verileri
│   ├── seyrek_grafik.svg            # Seyrek çizge performans grafiği
│   └── yogun_grafik.svg             # Yoğun çizge performans grafiği
├── server.py                        # C++ motorunu web arayüzüne bağlayan yerel sunucu
├── plot_results.py                  # Bağımlılıksız SVG grafik üreteci
└── run.bat                          # Windows hızlı derleme ve çalıştırma betiği