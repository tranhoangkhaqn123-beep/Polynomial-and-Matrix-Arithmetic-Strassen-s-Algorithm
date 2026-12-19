#include "Module_1/Matrix_Utilities.h"
#include "Module_2/Schoolbook_Multiply.h"
#include "Module_3/Strassen_Multiply.h"
#include <stdio.h>
#include <stdlib.h>
//Input
static void input_matrix(const char* name, double* M, int n) {
    printf("Enter the elements for the matrix %s (%dx%d):\n", name, n, n);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            scanf("%lf", &M[i * n + j]);
        }
    }
}

//Output
static void print_matrix(const char* title, const double* M, int n) {
    printf("\n%s:\n", title);
    for (int i = 0; i < n; i++) {
        printf("  [ ");
        for (int j = 0; j < n; j++) {
            printf("%8.2f ", M[i * n + j]);
        }
        printf("]\n");
    }
}


int main() {
    int n, testcase;
    printf("UNIT TEST\n");
    printf("Testcase 1: Comparison with hand-trace\n");
    printf("Testcase 2: Edge, special cases\n");
    printf("Testcase 3: Large scale input\n");
    printf("Testcase 4: Benchmark\n");
    printf("Enter the testcase: ");
    scanf("%d", &testcase);
    printf("Enter the dimensions of the square matrix n: ");
    if (scanf("%d", &n) != 1 || n <= 0) {
        printf("Not valid!\n");
        return 1;
    }

    double* A = allocate_matrix(n);
    double* B = allocate_matrix(n);
    double* C_school = allocate_matrix(n);

    input_matrix("A", A, n);
    input_matrix("B", B, n);

    int cutoff = 1;
    Schoolbook_Multiply(A, n, B, n, C_school, n, n);
    double* C_strassen = Strassen_Multiply(A, B, n, cutoff);

    //Testcase 1
    if (testcase == 1) {
        printf("TESTCASE 1\n");
        print_matrix("Schoolbook result: ", C_school, n);
        print_matrix("Strassen result: ", C_strassen, n);

        free_matrix(A);
        free_matrix(B);
        free_matrix(C_school);
        free_matrix(C_strassen);
        return 0;
    }
    if (testcase == 2) {
        printf("TESTCASE 2\n");
        print_matrix("Schoolbook result: ", C_school, n);
        print_matrix("Strassen result: ", C_strassen, n);

        free_matrix(A);
        free_matrix(B);
        free_matrix(C_school);
        free_matrix(C_strassen);
        return 0;
    }
}