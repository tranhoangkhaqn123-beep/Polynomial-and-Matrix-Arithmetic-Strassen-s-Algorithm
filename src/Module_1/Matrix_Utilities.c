#include "Matrix_Utilities.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
//Memory management
double* allocate_matrix(int n) {
    if (n <= 0) return NULL;
    double* mat = (double*) malloc ((size_t) n * n * sizeof(double));
    if (!mat) {
        printf("Memory allocation falied");
        exit(EXIT_FAILURE);
    }
    return mat;
}

void free_matrix(double* mat) {
    if (mat == NULL) return;
    else free(mat);
}


//Zero-padding to 2^k size
int next_power_of_two(int n) {
    if (n <= 1) return 1;
    int power = 1;
    while (power < n) {
        power = power * 2;
    }
    return power;
}

double* pad_matrix(const double* before, int n, int padded_n) {
    double* result = allocate_matrix(padded_n);
    if (!result) return NULL;
    memset(result, 0, (size_t)padded_n * padded_n * sizeof(double));
    if (before != NULL & n > 0) {
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                result[i * padded_n + j] = before[i * n + j];
            }
        }
    }
    return result;
}

double* unpad_matrix(const double *after, int padded_n, int n) {
    double* result = allocate_matrix(n);
    if (!result || !after || n <= 0) return result;

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            result[i * n + j] = after[i * padded_n + j];
        }
    }
    return result;
}


//Addition and subtraction two matrices
void add_matrix(const double* A, int sizeA, const double* B, int sizeB, double* C, int sizeC, int n) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            C[i * sizeC + j] = A[i *sizeA + j] + B[i * sizeB + j];
        }
    }
}

void sub_matrix(const double* A, int sizeA, const double* B, int sizeB, double* C, int sizeC, int n) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            C[i * sizeC + j] = A[i *sizeA + j] - B[i * sizeB + j];
        }
    }
}