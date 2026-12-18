#include "matrix.h"

int fill_a(int a[MAX_ROWS][MAX_COLS], const size_t rows, const size_t cols) {
    if (rows > MAX_ROWS || cols > MAX_COLS) {
        return RET_FAIL;
    }

    for (size_t i = 0; i < rows; i++) {
        for (size_t j = 0; j < cols; j++) {
            a[i][j] = (int)((i + 2 * j) % 6) - 2;
        }
    }

    return RET_SUCCESS;
}

int fill_b(int b[MAX_ROWS][MAX_COLS], int a[MAX_ROWS][MAX_COLS], const size_t rows, const size_t cols, int* out_idx) {
    if (rows > MAX_ROWS || cols > MAX_COLS || !out_idx) {
        return RET_FAIL;
    }

    int min_row = -1;
    int running_min = 0;
    int global_min = 0;
    int running_sum = 0;
    for (size_t i = 0; i < rows; i++) {
        for (size_t j = 0; j < cols; j++) {
            running_sum += a[i][j];

            if (running_sum < running_min) {
                running_min = running_sum;
            }

            b[i][j] = running_sum;
        }

        if (running_min < global_min) {
            global_min = running_min;
            min_row = i;
        }

        running_min = 0;
        running_sum = 0;
    }

    *out_idx = min_row;
    return RET_SUCCESS;
}
