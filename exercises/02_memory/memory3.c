// memory3.c - Destroy functions and the double pointer
//
// Matrix is a 2D array of int. Each row is a separate
// allocation.
//
// The contract of matrix_destroy changes in this exercise:
//
//     void matrix_destroy(Matrix **m);
//
// matrix_destroy frees the matrix and sets the caller's
// pointer to NULL. After matrix_destroy(&m), m is NULL. A
// second matrix_destroy(&m) does nothing, and
// matrix_destroy(NULL) does nothing.
//
// The file does not compile: main and the tests already call
// the new contract.
//
// TODO: fix matrix_destroy.

#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int **data;
    int rows;
    int cols;
} Matrix;

// matrix_create creates a matrix of rows x cols cells, all
// set to 0. It returns NULL if an allocation fails. A matrix
// can have 0 rows. With 1 row or more, cols must be at least
// 1.
Matrix *matrix_create(int rows, int cols) {
    Matrix *m = malloc(sizeof(Matrix));
    if (!m) return NULL;
    m->rows = rows;
    m->cols = cols;

    if (rows == 0) {
        m->data = NULL;
        return m;
    }

    m->data = malloc(sizeof(int *) * (size_t)rows);
    if (!m->data) {
        free(m);
        return NULL;
    }

    for (int i = 0; i < rows; i++) {
        m->data[i] = malloc(sizeof(int) * (size_t)cols);
        if (!m->data[i]) {
            for (int j = 0; j < i; j++) {
                free(m->data[j]);
            }
            free(m->data);
            free(m);
            return NULL;
        }
        for (int c = 0; c < cols; c++) {
            m->data[i][c] = 0;
        }
    }

    return m;
}

// matrix_set sets the cell (r, c) to val. It does nothing if
// (r, c) is out of range.
void matrix_set(Matrix *m, int r, int c, int val) {
    if (r >= 0 && r < m->rows && c >= 0 && c < m->cols) {
        m->data[r][c] = val;
    }
}

// matrix_get returns the cell (r, c). It returns -1 if
// (r, c) is out of range.
int matrix_get(const Matrix *m, int r, int c) {
    if (r >= 0 && r < m->rows && c >= 0 && c < m->cols) {
        return m->data[r][c];
    }
    return -1;
}

// The contract of matrix_destroy is at the top of the file.
void matrix_destroy(Matrix *m) {
    if (!m) return;
    free(m->data);
    free(m);
}

int main(void) {
    Matrix *m = matrix_create(3, 3);
    if (!m) {
        printf("Allocation failed!\n");
        return 1;
    }

    matrix_set(m, 0, 0, 1);
    matrix_set(m, 1, 1, 5);
    matrix_set(m, 2, 2, 9);

    printf("Matrix 3x3:\n");
    for (int r = 0; r < m->rows; r++) {
        for (int c = 0; c < m->cols; c++) {
            printf(" %3d", matrix_get(m, r, c));
        }
        printf("\n");
    }

    matrix_destroy(&m);
    printf("After destroy, m is %s\n",
           m == NULL ? "NULL" : "not NULL");
    return 0;
}
