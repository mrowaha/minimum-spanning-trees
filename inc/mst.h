#ifndef MST_H
#define MST_H

#include <stdio.h>
#include <stdbool.h>
#include "mm.h"


#define MST_PRIM             0
#define MST_KRUSKAL          1
#define MST_SOLLIN           2
#define MST_SOLLIN_PARALLEL  3

// here i opted to use the standard dbl max so that the INF definition is arch independent
#define MST_INF __DBL_MAX__

typedef struct graph_egde { int u, v; double w; } graph_edge;

struct mst_result {
    int num_edges;
    graph_edge *edges;
    // actual mst resulting weight
    double total_weight;
    int mst_type;
    // wall-clock execution time of the algorithm in milliseconds
    double exec_time_ms;
};

struct mst_result *new_mst_result(const int N, const int mst_type);
void free_mst_result(struct mst_result *r) __attribute__((nonnull(1)));
void add_edge_to_mst_result(struct mst_result *r, graph_edge e) __attribute__((nonnull(1)));
void write_mst_result(struct mst_result *r, FILE *f, bool one_indexed) __attribute__((nonnull(1, 2)));

/*
  each type of mst function that we have has the format of:
  -> return type is a mst_result
  -> accepts csrdata as the only param

  hence, the function type mst_fn abstracts them into one clean interface
*/
typedef struct mst_result *(*mst_fn)(const struct csrdata *);

struct mst_result *get_mst_result(const int mst_type, const struct csrdata *csr) __attribute__((nonnull(2)));
const char *mst_type_name(const int mst_type);

struct mst_result *prim_mst(const struct csrdata *csr) __attribute__((nonnull(1)));
struct mst_result *kruskal_mst(const struct csrdata *csr) __attribute__((nonnull(1)));
struct mst_result *sollin_mst(const struct csrdata *csr) __attribute__((nonnull(1)));
struct mst_result *sollin_parallel_mst(const struct csrdata *csr) __attribute__((nonnull(1)));

#endif
