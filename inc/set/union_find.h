#ifndef __UNIONFIND_H
#define __UNIONFIND_H

typedef struct union_find_set {
    int *parent;
    int *rank;
    int  n;
} union_find_set;

union_find_set *union_find_set_create(int n);
void union_find_set_free(union_find_set *u);
int union_find_set_find(union_find_set *u, int x);
void union_find_set_union(union_find_set *u, int x, int y);

#endif
