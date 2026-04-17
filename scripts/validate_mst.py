#!/usr/bin/env python3
"""
Compute reference MST using NetworkX and write it in the same format
as the C implementation for comparison.

Usage:
    python validate_mst.py <graph.mtx>

Output:
    networkx_<basename>_mst.txt
"""

import sys
import os
import scipy.io
import networkx as nx


def load_graph(mtx_file):
    mat = scipy.io.mmread(mtx_file).tocsr()
    G = nx.Graph()
    cx = mat.tocoo()
    for i, j, v in zip(cx.row, cx.col, cx.data):
        if i < j:
            G.add_edge(i + 1, j + 1, weight=v)
    return G


def main():
    if len(sys.argv) != 2:
        print(f"Usage: {sys.argv[0]} <graph.mtx>")
        sys.exit(1)

    mtx_file = sys.argv[1]
    basename = os.path.splitext(os.path.basename(mtx_file))[0]
    outname  = f"networkx_{basename}_mst.txt"

    G   = load_graph(mtx_file)
    mst = nx.minimum_spanning_tree(G, weight="weight", algorithm="prim")

    total_weight = sum(d["weight"] for _, _, d in mst.edges(data=True))
    edges = sorted((min(u, v), max(u, v)) for u, v in mst.edges())

    with open(outname, "w") as f:
        f.write(f"{total_weight:.6f}\n")
        for u, v in edges:
            f.write(f"{u} {v}\n")

    print(f"MST written to {outname}  (edges={len(edges)}  weight={total_weight:.6f})")


if __name__ == "__main__":
    main()
