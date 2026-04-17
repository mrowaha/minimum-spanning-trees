#include <stdlib.h>
#include "set/union_find.h"

union_find_set *union_find_set_create(int n) {
    union_find_set *u = malloc(sizeof(union_find_set));
    u->parent = malloc(n * sizeof(int));
    u->rank   = malloc(n * sizeof(int));
    u->n = n;
    for (int i = 0; i < n; i++) { 
      // each element starts as its own set
      u->parent[i] = i; u->rank[i] = 0; 
    }
    return u;
}

void union_find_set_free(union_find_set *u) {
    free(u->parent);
    free(u->rank);
    free(u);
}

// find implements path compression
int union_find_set_find(union_find_set *u, int x) {
  /*
    finding with path compression recursively finds the root
    and then flattens the tree

    e.g. lets say we have find(3) and the set for 3 is 3 -> 2 -> 1 -> 0
    then find(3) returns but compresses the tree height and we get
    3 -> 0
    2 -> 0
    1 -> 0
  */
    if (u->parent[x] != x)
        u->parent[x] = union_find_set_find(u, u->parent[x]);
    return u->parent[x];
}

// implements union by rank
void union_find_set_union(union_find_set *u, int x, int y) {
  // get roots of trees (sets) for x and for y
  int rx = union_find_set_find(u, x), ry = union_find_set_find(u, y);
  // if x and y belong to the same set
  if (rx == ry) return;
  // attach smaller tree under the larger
  if (u->rank[rx] < u->rank[ry]) { int t = rx; rx = ry; ry = t; }
  // with swapping always ensures the smaller tree attaches to the bigger one
  u->parent[ry] = rx;
  if (u->rank[rx] == u->rank[ry]) u->rank[rx]++;
}
