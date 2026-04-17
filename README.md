# CS502/474 Homework 2 — Minimum Spanning Tree Algorithms

Implements four MST algorithms

- **Prim**
- **Kruskal**
- **Sollin**
- **Sollin Parallel** — Sollin with OpenMP multi-threading

## Prerequisites

- GCC with OpenMP support (`gcc -fopenmp`)
- GNU Make

## Compile

```bash
make
```

Produces the `msthw2` binary. To clean build artifacts:

```bash
make clean
```

## Run

```bash
./msthw2 <algorithm> <graph.mtx> [-t <num_threads>]
```

| Argument           | Values                                                       |
| ------------------ | ------------------------------------------------------------ |
| `<algorithm>`      | `prim`, `kruskal`, `sollin`, `sollin_parallel`               |
| `<graph.mtx>`      | Path to a MatrixMarket-format graph file                     |
| `-t <num_threads>` | (Optional) Thread count for `sollin_parallel`; defaults to 1 |

### Examples

```bash
# Prim's algorithm on a sparse graph
./msthw2 prim sparse_graph500.mtx

# Kruskal on a dense graph
./msthw2 kruskal dense_graph2000.mtx

# Parallel Sollin with 8 threads
./msthw2 sollin_parallel mediumdense_graph1000.mtx -t 8
```
