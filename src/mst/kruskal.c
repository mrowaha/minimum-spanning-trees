#include <stdlib.h>
#include "mst.h"
#include "mm.h"
#include "set/union_find.h"

static int cmp_edge(const void *a, const void *b) {
    const graph_edge *ea = a, *eb = b;
    if (ea->w < eb->w) return -1;
    if (ea->w > eb->w) return  1;
    return 0;
}

struct mst_result *kruskal_mst(const struct csrdata *csr) {
    const int N = csr->num_of_rows, E = count_edges(csr);

    graph_edge *edges = malloc(E * sizeof(graph_edge));
    int idx = 0;
    for (int u = 0; u < N; u++) {
        for (int j = csr->row_ptr[u]; j < csr->row_ptr[u + 1]; j++) {
            int v = csr->col_idx[j];
            if (v > u) {
              // need this to prevent adding duplicate edges because CSR format stores both (v,u) and (u,v)
              edges[idx].u = u;
              edges[idx].v = v;
              edges[idx].w = csr->values ? csr->values[j] : 1.0; // edge weight is 1 is unweighted
              idx++;
            }
        }
    }
    // kruskal always starts with sorting the edges
    qsort(edges, E, sizeof(graph_edge), cmp_edge);

    union_find_set *uf = union_find_set_create(N);
    struct mst_result *r = new_mst_result(N, MST_KRUSKAL);
    // we iterate over all the edges until we have added N-1 edges this gives us the MST
    for (int i = 0; i < E && r->num_edges < N - 1; i++) {
      // if u and v are not connected (not in the same set)
      if (union_find_set_find(uf, edges[i].u) != union_find_set_find(uf, edges[i].v)) {
          // merge them
          union_find_set_union(uf, edges[i].u, edges[i].v);
          add_edge_to_mst_result(r, (graph_edge){edges[i].u, edges[i].v, edges[i].w});
      }
    }

    free(edges);
    union_find_set_free(uf);
    return r;
}
