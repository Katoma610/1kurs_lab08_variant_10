#include "matrix.h"
#include <stdio.h>

int main(void) {
    int a[MAX_ROWS][MAX_COLS];
    int rows, cols;

    printf("Enter number of rows R and columns C (1 <= R, C <= %d): ", MAX_ROWS);
    if (scanf("%d %d", &rows, &cols) != 2 || !(1 <= rows && rows <= MAX_ROWS) || !(1 <= cols && cols <= MAX_COLS)) {
        puts("Invalid input.");
        return 1;
    }

    if (fill_a(a, rows, cols) != RET_SUCCESS) {
        puts("Failed to fill matrix A.");
        return 1;
    }

    puts("Matrix A:");
    if (array_print(a, rows, cols) != RET_SUCCESS) {
        puts("Failed to print matrix A.");
        return 1;
    }

    int sum;

    for (int i = 0; i < rows; i++) {
        if (array_sum_row(a, i, cols, &sum) != RET_SUCCESS) {
            printf("Failed to sum row index %d.\n", i);
            return 1;
        }

        printf("Sum of row %d: %d\n", i, sum);
    }

    for (int i = 0; i < cols; i++) {
        if (array_sum_col(a, i, rows, &sum) != RET_SUCCESS) {
            printf("Failed to sum column index %d.\n", i);
            return 1;
        }

        printf("Sum of column %d: %d\n", i, sum);
    }

    int max_row, max_col;
    if (array_max(a, rows, cols, &max_row, &max_col) != RET_SUCCESS) {
        puts("Failed to get matrix max.");
        return 1;
    }
    printf("Matrix max is %d at (%d, %d)\n", a[max_row][max_col], max_row, max_col);

    if (rows == cols) {
        int s;

        if (array_sum_main_diag(a, rows, cols, &s) != RET_SUCCESS) {
            puts("Failed to sum main diagonal.");
            return 1;
        }
        printf("Sum of main diagonal: %d\n", s);

        if (array_sum_sec_diag(a, rows, cols, &s) != RET_SUCCESS) {
            puts("Failed to sum secondary diagonal.");
            return 1;
        }
        printf("Sum of secondary diagonal: %d\n", s);
    } else {
        puts("Matrix A is not a square matrix. Sum of diagonals will not be calculated.");
    }

    int b[MAX_ROWS][MAX_COLS];
    int min_row;
    if (fill_b(b, a, rows, cols, &min_row) != RET_SUCCESS) {
        puts("Failed to fill matrix B.");
        return 1;
    }

    puts("Matrix B:");
    if (array_print(b, rows, cols) != RET_SUCCESS) {
        puts("Failed to print matrix B.");
        return 1;
    }

    if (min_row == -1) {
        puts("There are no rows with negative intermediate totals in matrix B.");
    } else {
        printf("Row with minimal negative intermediate total in matrix B is row index %d\n", min_row);
    }

    return 0;
}
