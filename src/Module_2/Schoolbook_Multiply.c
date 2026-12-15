#include "Schoolbook_Multiply.h"
void Schoolbook_Multiply(const double* A, int sizeA, const double* B, int sizeB, double* C, int sizeC, int n) {
    if (!A || !B || !C || n <= 0) return;
    //Initialize matrix C
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            C[i * sizeC +j] = 0.0;
        }
    }

    //Matrix multiplication
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            double a_ij = A[i * sizeA + j];
            for (int k = 0; k < n; k++) {
                C[i * sizeC + k] += a_ij * B[j * sizeB + k];
            }
        }
    }
}