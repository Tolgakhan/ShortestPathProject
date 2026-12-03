import csv

data = {"Sparse": {}, "Dense": {}}

with open("results/benchmark_results.csv", "r", encoding="utf-8") as f:
    for row in csv.DictReader(f):
        gtype = row["GraphType"]
        alg = row["Algorithm"]
        data[gtype].setdefault(alg, []).append((int(row["V"]), float(row["AvgTimeMs"])))

styles = {
    "DijkstraArray": ("#1f77b4", "Dizi Tabanlı Dijkstra O(V²)"),
    "DijkstraHeap":  ("#2ca02c", "İkili Yığın Tabanlı Dijkstra O((V+E) log V)"),
    "BellmanFord":   ("#d62728", "Bellman-Ford O(VE)")
}

def make_svg(gtype, title, filename):
    W, H = 820, 480
    ml, mr, mt, mb = 80, 30, 55, 65
    pw, ph = W - ml - mr, H - mt - mb

    all_pts = [pt for pts in data[gtype].values() for pt in pts]
    max_v = max(p[0] for p in all_pts)
    max_t = max(p[1] for p in all_pts) * 1.1

    def sx(v): return ml + (v / max_v) * pw
    def sy(t): return mt + ph - (t / max_t) * ph

    lines = [
        f'<svg xmlns="http://www.w3.org/2000/svg" width="{W}" height="{H}" style="background:#fff;font-family:Segoe UI,Arial,sans-serif">',
        f'<text x="{W/2}" y="30" text-anchor="middle" font-size="16" font-weight="bold" fill="#222">{title}</text>'
    ]

    # Yatay ızgara ve Y ekseni
    for i in range(6):
        val = max_t * i / 5
        y = sy(val)
        lines.append(f'<line x1="{ml}" y1="{y:.1f}" x2="{W-mr}" y2="{y:.1f}" stroke="#e0e0e0" stroke-dasharray="4,4"/>')
        lines.append(f'<text x="{ml-10}" y="{y+4:.1f}" text-anchor="end" font-size="11" fill="#444">{val:.1f}</text>')

    # Dikey ızgara ve X ekseni
    for i in range(6):
        val = int(max_v * i / 5)
        x = sx(val)
        lines.append(f'<line x1="{x:.1f}" y1="{mt}" x2="{x:.1f}" y2="{mt+ph}" stroke="#e0e0e0" stroke-dasharray="4,4"/>')
        lines.append(f'<text x="{x:.1f}" y="{mt+ph+20}" text-anchor="middle" font-size="11" fill="#444">{val}</text>')

    # Eksen çizgileri ve etiketler
    lines.append(f'<line x1="{ml}" y1="{mt}" x2="{ml}" y2="{mt+ph}" stroke="#333" stroke-width="1.5"/>')
    lines.append(f'<line x1="{ml}" y1="{mt+ph}" x2="{W-mr}" y2="{mt+ph}" stroke="#333" stroke-width="1.5"/>')
    lines.append(f'<text x="{ml + pw/2}" y="{H-15}" text-anchor="middle" font-size="13" fill="#222">Düğüm Sayısı (V)</text>')
    lines.append(f'<text x="22" y="{mt + ph/2}" text-anchor="middle" font-size="13" fill="#222" transform="rotate(-90 22 {mt + ph/2})">Ortalama Süre (ms)</text>')

    # Veri serileri
    for alg, pts in data[gtype].items():
        color, _ = styles[alg]
        pts.sort()
        poly = " ".join(f"{sx(v):.1f},{sy(t):.1f}" for v, t in pts)
        lines.append(f'<polyline fill="none" stroke="{color}" stroke-width="2.5" points="{poly}"/>')
        for v, t in pts:
            lines.append(f'<circle cx="{sx(v):.1f}" cy="{sy(t):.1f}" r="4" fill="{color}"/>')

    # Gösterge (Legend)
    lx, ly = ml + 15, mt + 10
    lines.append(f'<rect x="{lx}" y="{ly}" width="315" height="74" fill="#fff" fill-opacity="0.9" stroke="#ccc" rx="4"/>')
    for idx, (alg, (color, label)) in enumerate(styles.items()):
        yy = ly + 20 + idx * 22
        lines.append(f'<line x1="{lx+10}" y1="{yy-4}" x2="{lx+32}" y2="{yy-4}" stroke="{color}" stroke-width="2.5"/>')
        lines.append(f'<circle cx="{lx+21}" cy="{yy-4}" r="3.5" fill="{color}"/>')
        lines.append(f'<text x="{lx+40}" y="{yy}" font-size="12" fill="#222">{label}</text>')

    lines.append('</svg>')
    with open(filename, "w", encoding="utf-8") as out:
        out.write("\n".join(lines))

make_svg("Sparse", "Seyrek Çizgelerde (E ≈ 4V) Çalışma Süresi Karşılaştırması", "results/seyrek_grafik.svg")
make_svg("Dense", "Yoğun Çizgelerde (E ≈ V²/4) Çalışma Süresi Karşılaştırması", "results/yogun_grafik.svg")
print("Grafikler 'results/' klasorune SVG olarak kaydedildi.")