import csv
import json
import os
import subprocess
from http.server import SimpleHTTPRequestHandler, ThreadingHTTPServer
from urllib.parse import parse_qs, urlparse

EXE_PATH = os.path.abspath("shortest_path.exe")
CSV_PATH = os.path.abspath("results/benchmark_results.csv")


class AppHandler(SimpleHTTPRequestHandler):
    def _send_json(self, payload, status=200):
        body = payload.encode("utf-8") if isinstance(payload, str) else json.dumps(payload, ensure_ascii=False).encode("utf-8")
        self.send_response(status)
        self.send_header("Content-Type", "application/json; charset=utf-8")
        self.send_header("Content-Length", str(len(body)))
        self.end_headers()
        self.wfile.write(body)

    def do_GET(self):
        parsed = urlparse(self.path)
        path = parsed.path

        if path == "/":
            self.path = "/ui/index.html"
            return super().do_GET()

        if path == "/api/campus-graph":
            res = subprocess.run([EXE_PATH, "--campus-graph"], capture_output=True, text=True)
            return self._send_json(res.stdout.strip() or '{"error":"Motor yanit vermedi"}')

        if path == "/api/campus-query":
            q = parse_qs(parsed.query)
            src = q.get("src", ["0"])[0]
            dst = q.get("dst", ["11"])[0]
            alg = q.get("alg", ["heap"])[0]
            res = subprocess.run([EXE_PATH, "--campus-query", src, dst, alg], capture_output=True, text=True)
            return self._send_json(res.stdout.strip() or '{"error":"Sorgu basarisiz"}')

        if path == "/api/verify":
            res = subprocess.run([EXE_PATH, "--verify"], capture_output=True, text=True)
            return self._send_json({"output": res.stdout.strip()})

        if path == "/api/benchmark-data":
            rows = []
            if os.path.exists(CSV_PATH):
                with open(CSV_PATH, "r", encoding="utf-8") as f:
                    rows = list(csv.DictReader(f))
            return self._send_json(rows)

        return super().do_GET()


if __name__ == "__main__":
    if not os.path.exists(EXE_PATH):
        print("HATA: shortest_path.exe bulunamadi. Once C++ kodunu derleyin.")
        raise SystemExit(1)

    port = 8000
    print(f"Sunucu baslatildi: http://localhost:{port}")
    print("Durdurmak icin Ctrl+C basin.")
    ThreadingHTTPServer(("127.0.0.1", port), AppHandler).serve_forever()