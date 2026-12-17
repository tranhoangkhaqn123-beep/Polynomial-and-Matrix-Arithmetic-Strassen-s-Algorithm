#include "Strassen_Multiply.h"
#include "../Module_1/Matrix_Utilities.h"
#include "../Module_2/Schoolbook_Multiply.h"
#include <stdio.h>
#include <stdlib.h>
//Internal recursive function
static void strassen_recursive(const double *A, int sizeA, const double* B, int sizeB, double* C, int sizeC, int n, int cutoff) {
    if (n <= cutoff || n <= 1) {
        Schoolbook_Multiply(A, sizeA, B, sizeB, C, sizeC, n);
        return;
    }
    //Divided matrix
    int half = n / 2;
    const double* A11 = A;
    const double* A12 = A + half;
    const double* A21 = A + half * sizeA;
    const double* A22 = A + half * sizeA + half;

    const double* B11 = B;
    const double* B12 = B + half;
    const double* B21 = B + half * sizeB;
    const double* B22 = B + half * sizeB + half;

    double* C11 = C;
    double* C12 = C + half;
    double* C21 = C + half * sizeC;
    double* C22 = C + half * sizeC + half;

    double* M1 = allocate_matrix(half);
    double* M2 = allocate_matrix(half);
    double* M3 = allocate_matrix(half);
    double* M4 = allocate_matrix(half);
    double* M5 = allocate_matrix(half);
    double* M6 = allocate_matrix(half);
    double* M7 = allocate_matrix(half);
    double* T1 = allocate_matrix(half); //temporary storage matrix
    double* T2 = allocate_matrix(half); //temporary storage matrix


    //M1 = (A11 + A22) * (B11 + B22)
    add_matrix(A11, sizeA, A22, sizeA, T1, half, half);
    add_matrix(B11, sizeB, B22, sizeB, T2, half, half);
    strassen_recursive(T1, half, T2, half, M1, half, half, cutoff);

    //M2 = (A21 + A22) * B11
    add_matrix(A21, sizeA, A22, sizeA, T1, half, half);
    strassen_recursive(T1, half, B11, sizeB, M2, half, half, cutoff);

    //M3 = A11 * (B12 - B22)
    sub_matrix(B12, sizeB, B22, sizeB, T1, half, half);
    strassen_recursive(A11, sizeA, T1, half, M3, half, half, cutoff);

    //M4 = A22 * (B21 - B11)
    sub_matrix(B21, sizeB, B11, sizeB, T1, half, half);
    strassen_recursive(A22, sizeA, T1, half, M4, half, half, cutoff);

    //M5 = (A11 + A12) * B22
    add_matrix(A11, sizeA, A12, sizeA, T1, half, half);
    strassen_recursive(T1, half, B22, sizeB, M5, half, half, cutoff);

    //M6 = (A21 - A11) * (B11 + B12)
    sub_matrix(A21, sizeA, A11, sizeA, T1, half, half);
    add_matrix(B11, sizeB, B12, sizeB, T2, half, half);
    strassen_recursive(T1, half, T2, half, M6, half, half, cutoff);

    //M7 = (A12 - A22) * (B21 + B22)
    sub_matrix(A12, sizeA, A22, sizeA, T1, half, half);
    add_matrix(B21, sizeB, B22, sizeB, T2, half, half);
    strassen_recursive(T1, half, T2, half, M7, half, half, cutoff);

    //C11 = M1 + M4 - M5 + M7
    add_matrix(M1, half, M4, half, T1, half, half);
    sub_matrix(T1, half, M5, half, T2, half, half);
    sub_matrix(T2, half, M7, half, C11, sizeC, half);
    
    //C12 = M3 + M5
    add_matrix(M3, half, M5, half, C12, sizeC, half);

    //C21 = M2 + M4
    add_matrix(M2, half, M4, half, C21, sizeC, half);

    //C22 = M1 - M2 + M3 + M6
    sub_matrix(M1, half, M2, half, T1, half, half);
    add_matrix(T1, half, M3, half, T2, half, half);
    add_matrix(T2, half, M6, half, C22, sizeC, half);

    free_matrix(M1); free_matrix(M4); free_matrix(M7);
    free_matrix(M2); free_matrix(M5); free_matrix(T1);
    free_matrix(M3); free_matrix(M6); free_matrix(T2);
}


double* Strassen_Multiply(const double* A, const double* B, int n, int cutoff) {
    if (!A || !B || n <= 0) return NULL;
    
    int padded_n = next_power_of_two(n);
    double* padA = pad_matrix(A, n, padded_n);
    double* padB = pad_matrix(B, n, padded_n);
    double* padC = allocate_matrix(padded_n);

    strassen_recursive(padA, padded_n, padB, padded_n, padC, padded_n, padded_n, cutoff);
    double* result = unpad_matrix(padC, padded_n, n);

    free_matrix(padA); free_matrix(padB); free_matrix(padC);
    return result;
}
