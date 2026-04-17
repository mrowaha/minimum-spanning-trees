#!/usr/bin/env python3
"""
Compare prim/kruskal/sollin MST results against NetworkX ground truth.

For each graph, checks:
  - Weight match (within TOLERANCE)
  - Edge set match (alt edges with same weight are valid MSTs, reported but not failures)
"""

import os
import glob

ALGOS     = ["prim", "kruskal", "sollin"]
TOLERANCE = 1e-3


def read_result(path):
    with open(path) as f:
        lines = f.read().splitlines()
    weight = float(lines[0])
    edges = set()
    for line in lines[1:]:
        if line.strip():
            u, v = map(int, line.split())
            edges.add((min(u, v), max(u, v)))
    return weight, edges


def main():
    nx_files  = sorted(glob.glob("networkx_*_mst.txt"))
    basenames = [
        os.path.basename(f).replace("networkx_", "").replace("_mst.txt", "")
        for f in nx_files
    ]

    failures = []
    all_ok   = True

    for base in basenames:
        nx_w, nx_e = read_result(f"networkx_{base}_mst.txt")
        for algo in ALGOS:
            algo_file = f"{algo}_{base}_mst.txt"
            if not os.path.exists(algo_file):
                print(f"  MISSING  {algo_file}")
                failures.append((base, algo, "missing"))
                all_ok = False
                continue

            algo_w, algo_e = read_result(algo_file)
            weight_ok = abs(algo_w - nx_w) <= TOLERANCE
            edges_ok  = algo_e == nx_e

            if not weight_ok:
                print(f"  WEIGHT MISMATCH  {algo:8s}  {base}  got={algo_w:.6f}  expected={nx_w:.6f}  diff={abs(algo_w - nx_w):.6f}")
                failures.append((base, algo, f"weight got={algo_w:.6f} expected={nx_w:.6f}"))
                all_ok = False
            elif not edges_ok:
                sym_diff = len(algo_e.symmetric_difference(nx_e))
                print(f"  ALT EDGES (OK)   {algo:8s}  {base}  weight matches, edge set differs by {sym_diff} edges")
            else:
                print(f"  OK               {algo:8s}  {base}")

    print()
    if all_ok:
        print("All algorithms match ground truth on all graphs.")
    else:
        print(f"{len(failures)} failure(s) detected:")
        for base, algo, reason in failures:
            print(f"  {algo:8s}  {base}  -> {reason}")


if __name__ == "__main__":
    main()
