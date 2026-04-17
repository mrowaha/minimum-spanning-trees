import networkx as nx
import random
import sys
import os

def generate_and_save_symmetric_graph(n, density, filename, weight_range=(0.0, 1.0)):
    print(f"Generating connected graph for {filename}...")

    G = nx.fast_gnp_random_graph(n, density, directed=False)
    while not nx.is_connected(G):
        print("Graph was disconnected, regenerating...")
        G = nx.fast_gnp_random_graph(n, density, directed=False)

    n_nodes = len(G.nodes)
    edges = list(G.edges())
    n_edges = len(edges)

    with open(filename, 'w') as f:
        f.write('%%MatrixMarket matrix coordinate real symmetric\n')
        f.write(f'{n_nodes} {n_nodes} {n_edges}\n')

        for u, v in edges:
            row = max(u, v) + 1  # 1-based indexing
            col = min(u, v) + 1
            weight = random.uniform(weight_range[0], weight_range[1])
            f.write(f'{row} {col} {weight:.6f}\n')

    print(f"Saved {filename} with {n_nodes} nodes and {n_edges} undirected edges.")

if len(sys.argv) < 2:
    print("Usage: python generate_symmetric_graph.py <num_of_nodes>")
    sys.exit(1)

num_of_nodes = int(sys.argv[1])
mm_dir = os.path.join(os.path.dirname(os.path.abspath(__file__)), 'mm')

generate_and_save_symmetric_graph(num_of_nodes, 0.05, os.path.join(mm_dir, f'sparse_graph{num_of_nodes}.mtx'))

generate_and_save_symmetric_graph(num_of_nodes, 0.5, os.path.join(mm_dir, f'mediumdense_graph{num_of_nodes}.mtx'))

generate_and_save_symmetric_graph(num_of_nodes, 0.9, os.path.join(mm_dir, f'dense_graph{num_of_nodes}.mtx'))
