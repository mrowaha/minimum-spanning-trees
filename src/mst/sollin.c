#include <stdlib.h>
#include <stdbool.h>
#include "mst.h"
#include "set/union_find.h"

typedef struct { int u, v; double w; bool valid; } cheap_edge;

static int is_preferred(int u1, int v1, double w1, const cheap_edge *ce, int N) {
  // valid flag only tells us the the current ce is known to be the cheapest
  // e.g. we are encountering an edge for a vertex v for the first time
  if (!ce->valid) return 1;

  if (w1 < ce->w)  return 1;
  if (w1 > ce->w)  return 0;

  // else break the weight tie with lexicographic order check (u,v)
  int a1 = u1 < v1 ? u1 : v1, 
      b1 = u1 < v1 ? v1 : u1,
      a2 = ce->u < ce->v ? ce->u : ce->v,
      b2 = ce->u < ce->v ? ce->v : ce->u;
  if (a1 != a2) return a1 < a2;
  return b1 < b2;
}

struct mst_result *sollin_mst(const struct csrdata *csr) {
  /**
   * sollin's algorithm works in phases
   * in each phase, every component picks its cheapest outgoing edge and all those edges are added
   * simultaneously
   */


    int N = csr->num_of_rows;

    union_find_set *uf = union_find_set_create(N);

    // at any point, cheapest[i] will store the best edge for component rooted at i
    // initially each vertex starts as its own component
    cheap_edge *cheapest = malloc(N * sizeof(cheap_edge));

    struct mst_result *r = new_mst_result(N, MST_SOLLIN);

    bool completed = false;
    while (!completed) {
      // each iteration is one sollin phase
      // for each phase, reset the valid flag on the cheap edge

      // since in each phase the components change the cheapest edge mean meaningless in this phase
      // since we have new components we need to redetermine the cheapest edge
      for (int i = 0; i < N; i++) {
        cheapest[i].valid = false;
      }
      // scan each vertex u and every edge (u, v). for each edge
      // check if the edge crosses two different components
        for (int u = 0; u < N; u++) {
            int cu = union_find_set_find(uf, u);
            for (int j = csr->row_ptr[u]; j < csr->row_ptr[u + 1]; j++) {
                int    v  = csr->col_idx[j];
                int    cv = union_find_set_find(uf, v);
                // this skips internal edges and ensures that if cond is false, we only check the edges leaving the component
                if (cu == cv) continue;
                
                double w  = csr->values ? csr->values[j] : 1.0;
                if (is_preferred(u, v, w, &cheapest[cu], N)) {
                    cheapest[cu] = (cheap_edge){u, v, w, true};
                }
                if (is_preferred(u, v, w, &cheapest[cv], N)) {
                    cheapest[cv] = (cheap_edge){u, v, w, true};
                }
            }
        }

        // check if some components were merged
        bool found = false;
        for (int i = 0; i < N; i++) {
          if (cheapest[i].valid) { 
            found = true;
            break; 
          }
        }
        // if no component found an outgoing edge, then the graph is fully merged
        if (!found) { 
          completed = true;
          break;
        }

        // add newly found cheapest edges to MST
        for (int i = 0; i < N; i++) {
            if (!cheapest[i].valid) continue;
            int u = cheapest[i].u, v = cheapest[i].v;
            // if u v were already merged e.g. by the edge (v, u) from component(v) to component(u) then skip
            if (union_find_set_find(uf, u) == union_find_set_find(uf, v)) 
              continue;
            // otherwise merge these two components
            union_find_set_union(uf, u, v);
            int a = u, b = v;
            if (a > b) { int t = a; a = b; b = t; }
            add_edge_to_mst_result(r, (graph_edge){a, b, cheapest[i].w});
        }
    }

    free(cheapest);
    union_find_set_free(uf);
    return r;
}
