#ifndef _MM_H_
#define _MM_H_

#define MM_MAXLINE 1000

struct mmdata {

	int N, M, NNZ;
	int *x;
	int *y;
	double *v;

	int symmetricity;
	int binary;
	int ndiagonal;
	int realnnz;
};

struct point 
{

	int x, y;
};

struct csrdata {
	int num_of_rows;
    int *row_ptr;
    int *col_idx;
    double *values;  // NULL if binary
};

int initialize_mm(char *file, struct mmdata *mm);
void convert_to_csr(struct mmdata *mm, struct csrdata *csr);
void printmm(struct mmdata *mm, char *file);
void freemm(struct mmdata *mm);
void freecsr(struct csrdata *csr);


// csr data structure helper functions
int count_edges(const struct csrdata *csr) __attribute__((nonnull(1)));

#endif 
