#include "matrix.h"
#include <stdio.h>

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

int array_sum_row(int arr[MAX_ROWS][MAX_COLS], const size_t row, const size_t cols, int* out) {
    if (!out || row >= MAX_ROWS || cols > MAX_COLS) {
        return RET_FAIL;
    }

    int s = 0;
    for (size_t i = 0; i < cols; i++) {
        s += arr[row][i];
    }

    *out = s;
    return RET_SUCCESS;
}

int array_sum_col(int arr[MAX_ROWS][MAX_COLS], const size_t col, const size_t rows, int* out) {
    if (!out || col >= MAX_COLS || rows > MAX_ROWS) {
        return RET_FAIL;
    }

    int s = 0;
    for (size_t i = 0; i < rows; i++) {
        s += arr[i][col];
    }

    *out = s;
    return RET_SUCCESS;
}

int array_max(int arr[MAX_ROWS][MAX_COLS], const size_t rows, const size_t cols, int* out_idx_row, int* out_idx_col) {
    if (rows > MAX_ROWS || cols > MAX_COLS || !out_idx_row || !out_idx_col) {
        return RET_FAIL;
    }

    if (rows == 0 || cols == 0) {
        *out_idx_row = *out_idx_col = -1;
        return RET_SUCCESS;
    }

    int max = arr[0][0];
    int idx_row = 0;
    int idx_col = 0;

    for (size_t i = 0; i < rows; i++) {
        for (size_t j = 0; j < cols; j++) {
            if (arr[i][j] > max) {
                max = arr[i][j];
                idx_row = i;
                idx_col = j;
            }
        }
    }

    *out_idx_row = idx_row;
    *out_idx_col = idx_col;
    return RET_SUCCESS;
}

int array_sum_main_diag(int arr[MAX_ROWS][MAX_COLS], const size_t rows, const size_t cols, int* out) {
    if (rows > MAX_ROWS || cols > MAX_COLS || rows != cols || !out) {
        return RET_FAIL;
    }

    int s = 0;
    for (size_t i = 0; i < rows; i++) {
        s += arr[i][i];
    }

    *out = s;
    return RET_SUCCESS;
}

int array_sum_sec_diag(int arr[MAX_ROWS][MAX_COLS], const size_t rows, const size_t cols, int* out) {
    if (rows > MAX_ROWS || cols > MAX_COLS || rows != cols || !out) {
        return RET_FAIL;
    }

    int s = 0;
    for (size_t i = 0; i < rows; i++) {
        s += arr[i][cols - 1 - i];
    }

    *out = s;
    return RET_SUCCESS;
}

int array_print(int arr[MAX_ROWS][MAX_COLS], const size_t rows, const size_t cols) {
    if (rows > MAX_ROWS || cols > MAX_COLS) {
        return RET_FAIL;
    }

    if (rows == 0 || cols == 0) {
        return RET_SUCCESS;
    }

    for (size_t i = 0; i < rows; i++) {
        for (size_t j = 0; j < cols; j++) {
            printf(" %d", arr[i][j]);
        }

        putchar('\n');
    }

    return RET_SUCCESS;
}
