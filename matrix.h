#ifndef MATRIX_H
#define MATRIX_H

#include <stddef.h>

#define RET_SUCCESS 0
#define RET_FAIL    -1

#define MAX_ROWS 100
#define MAX_COLS 100

int fill_a(int a[MAX_ROWS][MAX_COLS], const size_t rows, const size_t cols);
int fill_b(int b[MAX_ROWS][MAX_COLS], int a[MAX_ROWS][MAX_COLS], const size_t rows, const size_t cols, int* out_idx);

#endif
