#define _POSIX_C_SOURCE 200809L // add before time.h to satisfy the IDE :)
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>
#include "mst.h"

struct mst_result *new_mst_result(const int N, const int mst_type) {
  struct mst_result *r = malloc(sizeof(struct mst_result));
  // MST node is a tree so the number of edges is always one less than N
  r->edges = malloc((N - 1) * sizeof(graph_edge));
  r->total_weight = 0.0;
  r->num_edges = 0;
  r->mst_type = mst_type;
  return r;
}

// compare graph_edges lexicographically by (u, v)
static int cmp_edges(const void *a, const void *b) {
    const graph_edge *ea = a, *eb = b;
    if (ea->u != eb->u) return ea->u - eb->u;
    return ea->v - eb->v;
}

void write_mst_result(struct mst_result *r, FILE *f, bool one_indexed) {
    graph_edge *sorted = malloc(r->num_edges * sizeof(graph_edge));
    for (int i = 0; i < r->num_edges; i++)
        sorted[i] = r->edges[i];
    qsort(sorted, r->num_edges, sizeof(graph_edge), cmp_edges);

    fprintf(f, "%.6f\n", r->total_weight);
    int off = one_indexed ? 1 : 0;
    for (int i = 0; i < r->num_edges; i++)
        fprintf(f, "%d %d\n", sorted[i].u + off, sorted[i].v + off);

    free(sorted);
}

void add_edge_to_mst_result(struct mst_result *r, graph_edge e) {
  // as r->num_edges is incremented when an edge is added, we can use it as an index
  r->edges[r->num_edges] = e;
  r->total_weight += e.w;
  r->num_edges++;
}


void free_mst_result(struct mst_result *r) {
  free(r->edges);
  free(r);
}

struct mst_result *get_mst_result(const int mst_type, const struct csrdata *csr) {
  mst_fn algo = NULL;
  if      (mst_type == MST_PRIM)            algo = prim_mst;
  else if (mst_type == MST_KRUSKAL)         algo = kruskal_mst;
  else if (mst_type == MST_SOLLIN_PARALLEL) algo = sollin_parallel_mst;
  else                                      algo = sollin_mst;

  struct timespec t_start, t_end;
  clock_gettime(CLOCK_MONOTONIC, &t_start);
  struct mst_result *r = algo(csr);
  clock_gettime(CLOCK_MONOTONIC, &t_end);

  r->exec_time_ms = (t_end.tv_sec  - t_start.tv_sec)  * 1000.0
                  + (t_end.tv_nsec - t_start.tv_nsec) / 1e6;
  return r;
}

const char *mst_type_name(const int mst_type) {
    switch (mst_type) {
        case MST_PRIM:            return "prim";
        case MST_KRUSKAL:         return "kruskal";
        case MST_SOLLIN:          return "sollin";
        case MST_SOLLIN_PARALLEL: return "sollin_parallel";
        default:                  return NULL;
    }
}