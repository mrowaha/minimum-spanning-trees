#include <stdlib.h>
#include <stdbool.h>
#include <omp.h>
#include "mst.h"
#include "set/union_find.h"


typedef struct { int u, v; double w; bool valid; } cheap_edge;

static int is_preferred_p(int u1, int v1, double w1, const cheap_edge *ce)
{
  // this is the same function as is for the sollic mst just uses the new cheap edge type
    if (!ce->valid) return 1;

    if (w1 < ce->w)  return 1;
    if (w1 > ce->w)  return 0;

    int a1 = u1 < v1 ? u1 : v1,
        b1 = u1 < v1 ? v1 : u1,
        a2 = ce->u < ce->v ? ce->u : ce->v,
        b2 = ce->u < ce->v ? ce->v : ce->u;

    if (a1 != a2) return a1 < a2;
    return b1 < b2;
}

struct mst_result *sollin_parallel_mst(const struct csrdata *csr) {
    int N = csr->num_of_rows;

    union_find_set *uf = union_find_set_create(N);
    struct mst_result *r = new_mst_result(N, MST_SOLLIN_PARALLEL);

    int nthreads = omp_get_max_threads();

    // each thread has its own 'private workspace' for example
    // thread 0 goes from 0 to N-1
    // thread 1 goes from N to 2N-1 ...
    cheap_edge *local_cheapest =
        malloc((size_t)nthreads * N * sizeof(cheap_edge));
    // the global cheapest
    cheap_edge *cheapest = malloc(N * sizeof(cheap_edge));

    // used in each phase to precompute roots of components before parallel kicks
    int *comp = malloc(N * sizeof(int));

    bool completed = false;
    while (!completed) {
      /*
        like the serial implementation of sollin, this parallel implementation also uses the concept of a phase
        in the algorithm. To summarize, the phase is as follows:
        1. first we identify the current components (or the disjoint sets)
        2. each component will find its cheapest outgoing edge
        3. merge components using those edges
        4. repeat until only one component is left

        BUt here, the second part can be done in parallel
      */

        // before the parallel region, need to precompute the component roots
        // because find() on the set uses path compression (not readonly) so we would
        // have to use sync primitives like omp barrier which kills performance
        for (int i = 0; i < N; i++)
            comp[i] = union_find_set_find(uf, i);

        /* ------------------------------------------------------------------ *
         * Step 2 (parallel): scan edges, build per-thread cheapest arrays.   *
         * ------------------------------------------------------------------ */
#pragma omp parallel num_threads(nthreads)
        {
            int tid = omp_get_thread_num();
            cheap_edge *lc = &local_cheapest[(size_t)tid * N];

            // since each lc is a private workspace can easily skip barrier/
            for (int i = 0; i < N; i++) lc[i].valid = false;

// with the following omp declarative, this is where we are going to do the actual parallel execution
// omp 'schedules' the following for loop over the vertices and evenly divides the vertices among them
// so that is where the local_cheapest_edge per thread comes from. each thread finds the cheapest edge for a component for the vertices that it sees
#pragma omp for schedule(static)
            for (int u = 0; u < N; u++) {
                int cu = comp[u];
                for (int j = csr->row_ptr[u]; j < csr->row_ptr[u + 1]; j++) {
                    int    v  = csr->col_idx[j];
                    double w  = csr->values ? csr->values[j] : 1.0;
                    int    cv = comp[v];
                    if (cu == cv) continue;

                    if (is_preferred_p(u, v, w, &lc[cu]))
                        lc[cu] = (cheap_edge){u, v, w, true};
                    if (is_preferred_p(u, v, w, &lc[cv]))
                        lc[cv] = (cheap_edge){u, v, w, true};
                }
            }
            // omp for schedule implicit barrier - all threads join here and then continue

// compute the global cheap edge in parallel by dividing the vertices/components again
#pragma omp for schedule(static)
            for (int i = 0; i < N; i++) {
                cheapest[i].valid = false;
                for (int t = 0; t < nthreads; t++) {
                    cheap_edge *ce = &local_cheapest[(size_t)t * N + i];
                    if (ce->valid &&
                        is_preferred_p(ce->u, ce->v, ce->w, &cheapest[i]))
                        cheapest[i] = *ce;
                }
            }
        } /* omp parallel end */

        bool found = false;
        for (int i = 0; i < N; i++)
            if (cheapest[i].valid) { found = true; break; }
        if (!found) { completed = true; break; }

        for (int i = 0; i < N; i++) {
            if (!cheapest[i].valid) continue;
            int u = cheapest[i].u, v = cheapest[i].v;
            double w = cheapest[i].w;
            /* Re-check: a prior union in this phase may have merged u and v */
            if (union_find_set_find(uf, u) == union_find_set_find(uf, v))
                continue;
            union_find_set_union(uf, u, v);
            int a = u, b = v;
            if (a > b) { int t = a; a = b; b = t; }
            add_edge_to_mst_result(r, (graph_edge){a, b, w});
        }
    }

    free(local_cheapest);
    free(comp);
    free(cheapest);
    union_find_set_free(uf);
    return r;
}
