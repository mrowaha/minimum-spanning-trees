#!/usr/bin/env python3
"""
Run msthw2 for every (algo, graph) combination and collect execution times.
Output: bench_results.json
"""

import subprocess
import re
import json
import os

EXE   = "./msthw2"
MM_DIR = "./mm"

ALGOS = ["prim", "kruskal", "sollin"]

# Pattern: "time=<float> ms"
TIME_RE = re.compile(r"time=([\d.]+) ms")

# Classify a filename into (graph_type, size_key)
def classify(fname):
    base = fname.replace(".mtx", "")
    for prefix in ("dense_graph", "mediumdense_graph", "sparse_graph"):
        if base.startswith(prefix):
            size = base[len(prefix):]
            graph_type = prefix.replace("_graph", "")
            return graph_type, size
    # fallback: real-world graphs
    return "real", base


def run(algo, mtx_path):
    result = subprocess.run(
        [EXE, algo, mtx_path],
        capture_output=True, text=True
    )
    if result.returncode != 0:
        raise RuntimeError(f"{EXE} {algo} {mtx_path} failed:\n{result.stderr}")
    m = TIME_RE.search(result.stdout)
    if not m:
        raise RuntimeError(f"Could not parse time from output:\n{result.stdout}")
    return float(m.group(1))


def main():
    graphs = sorted(os.listdir(MM_DIR))

    # Build nested structure: results[algo][graph_type][size] = ms
    results = {algo: {} for algo in ALGOS}

    for algo in ALGOS:
        for fname in graphs:
            if not fname.endswith(".mtx"):
                continue
            graph_type, size = classify(fname)
            mtx_path = os.path.join(MM_DIR, fname)
            print(f"  {algo:12s}  {graph_type:12s}  {size} ...", end="", flush=True)
            ms = run(algo, mtx_path)
            print(f" {ms:.3f} ms")
            results[algo].setdefault(graph_type, {})[size] = round(ms, 3)

    out_path = "bench_results.json"
    with open(out_path, "w") as f:
        json.dump(results, f, indent=2)
    print(f"\nResults written to {out_path}")


if __name__ == "__main__":
    main()
