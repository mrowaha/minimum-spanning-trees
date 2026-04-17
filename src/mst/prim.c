#include <stdlib.h>
#include <stdbool.h>
#include "mst.h"
#include "heap/binary.h"

struct mst_result *prim_mst(const struct csrdata *csr) {
    int N = csr->num_of_rows;

    // at any point in the algorithm key[v] for a given vertex v is going tell us the cheapest edge weight to connect v to MST
    double *key = malloc(N * sizeof(double));
    // at any point in the algo, parent[v] tells the parent from which v is connected to MST
    int *parent = malloc(N * sizeof(int));
    // for a given vertex v at any point in_tree[v] maintains whether v is part of MST or not
    bool *in_tree = calloc(N, sizeof(bool)); // calloc ensures all are false initially

    for (int i = 0; i < N; i++) { 
      key[i] = MST_INF; 
      parent[i] = -1; 
    }
    
    // prim algorithm can be started from any node but here chosing to start from vertex 0
    key[0] = 0.0;

    BinHeap *h = bin_heap_create(N);
    for (int i = 0; i < N; i++) {
      bin_heap_insert(h, i, key[i]);
    }

    while (!bin_heap_is_empty(h)) {
        // deque the next cheapest edge
        BinHeapNode node = bin_heap_extract_min(h);
        int u = node.vertex;
        in_tree[u] = true;

        // crs->row_ptr[u] contains index for the first neighbour of u
        // csr->row_ptr[u+1] contains the index-1 for the last neighbour of u
        for (int j = csr->row_ptr[u]; j < csr->row_ptr[u + 1]; j++) {
            int v = csr->col_idx[j];
            double w = csr->values ? csr->values[j] : 1.0; // if unweighted, just treat each edge as 1
            if (!in_tree[v] && h->pos[v] != -1 && w < key[v]) {
                /*
                  relax edges conditions are:
                  1. not in MST already
                  2. is still in the heap
                  3. this edge is a cheaper connection to MST
                */
                key[v]    = w;
                parent[v] = u;
                bin_heap_decrease_key(h, v, w);
            }
        }
    }

    struct mst_result *r = new_mst_result(N, MST_PRIM);
    for (int v = 1; v < N; v++) {
      // skip the root hence v starts from 1
        if (parent[v] == -1) continue;
        int a = parent[v], b = v;
        if (a > b) { int t = a; a = b; b = t; }
        add_edge_to_mst_result(r, (graph_edge){a, b, key[v]});
    }

    bin_heap_free(h);
    free(key);
    free(parent);
    free(in_tree);
    return r;
}
