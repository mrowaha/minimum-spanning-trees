#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <omp.h>

#include "mm.h"
#include "mst.h"


// extract base name from a file path only, stripping directory and extension
static void extract_basename(const char *path, char *out, int outlen) {
    const char *slash = strrchr(path, '/');
    const char *start = slash ? slash + 1 : path;
    strncpy(out, start, outlen - 1);
    out[outlen - 1] = '\0';
    char *dot = strrchr(out, '.');
    if (dot) *dot = '\0';
}

static int run_and_write(const int mst_type, const struct csrdata *csr, const char *mmfile) {
    char base[256];
    int rc = 0;
    extract_basename(mmfile, base, sizeof(base));
    char outname[512];
    snprintf(outname, sizeof(outname), "%s_%s_mst.txt", mst_type_name(mst_type), base);

    FILE *f = fopen(outname, "w");
    if (!f) {
        perror("fopen output");
        rc = -1;
        goto done;
    }

    struct mst_result *result = get_mst_result(mst_type, csr);
    write_mst_result(result, f, true);
    fclose(f);
    printf("MST written to %s  (edges=%d  weight=%.6f  time=%.3f ms)\n",
           outname, result->num_edges, result->total_weight, result->exec_time_ms);

    free_mst_result(result);
    done:
    return rc;
}

int main(const int argc, const char * const argv[]) {
    if (argc < 3) {
        fprintf(stderr, "Usage: %s <prim|kruskal|sollin|sollin_parallel> <graph.mtx> [-t <num_threads>]\n", argv[0]);
        return EXIT_FAILURE;
    }

    for (int i = 3; i + 1 < argc; i++) {
        if (strcmp(argv[i], "-t") == 0) {
            int n = atoi(argv[i + 1]);
            if (n > 0) omp_set_num_threads(n);
            break;
        }
    }

    const char *mst_name = argv[1];
    int mst_type = -1;

    if      (strcmp(mst_name, "prim")            == 0) mst_type = MST_PRIM;
    else if (strcmp(mst_name, "kruskal")         == 0) mst_type = MST_KRUSKAL;
    else if (strcmp(mst_name, "sollin")          == 0) mst_type = MST_SOLLIN;
    else if (strcmp(mst_name, "sollin_parallel") == 0) mst_type = MST_SOLLIN_PARALLEL;

    if (mst_type == -1) {
        fprintf(stderr, "Unknown MST name '%s'. Use one of ['prim', 'kruskal', 'sollin', 'sollin_parallel']\n", mst_name);
        return EXIT_FAILURE;
    }

    const char *mmfile = argv[2];
    struct mmdata *mm = malloc(sizeof(struct mmdata));

    if (initialize_mm((char *)mmfile, mm) != 0) {
        fprintf(stderr, "Failed to read graph file: %s\n", mmfile);
        free(mm);
        return EXIT_FAILURE;
    }

    struct csrdata csr;
    convert_to_csr(mm, &csr);

    int rc = run_and_write(mst_type, &csr, mmfile);
    freecsr(&csr);
    freemm(mm);
    return rc == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}
