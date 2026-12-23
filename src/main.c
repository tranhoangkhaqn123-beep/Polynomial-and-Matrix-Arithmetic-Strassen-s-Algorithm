#include "Module_1/Matrix_Utilities.h"
#include "Module_2/Schoolbook_Multiply.h"
#include "Module_3/Strassen_Multiply.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#define EPS 1e-6
//Input
static void input_matrix(const char* name, double* M, int n) {
    printf("Enter the elements for the matrix %s (%dx%d):\n", name, n, n);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            scanf("%lf", &M[i * n + j]);
        }
    }
}

//Random matrix
static void random_matrix(double *M, int n) {
    for (int i = 0; i < n * n; i++) {
        M[i] = ((double) rand() / RAND_MAX) * 20.0 - 10.0;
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

//Comparisons
static double max_abs_diff(const double *X, const double *Y, int n) {
    double max_diff = 0.0;
    for (int i = 0; i < n * n; i++) {
        double diff = fabs(X[i] - Y[i]);
        if (diff > max_diff) max_diff = diff;
    }
    return max_diff;
}



int main() {
    int n, testcase;
    int cutoff = 1;
    printf("UNIT TEST\n");
    printf("Testcase 1: Comparison with hand-trace\n");
    printf("Testcase 2: Edge, special cases\n");
    printf("Testcase 3: Large scale input\n");
    printf("Testcase 4: Benchmark\n");
    printf("Enter the testcase: ");
    scanf("%d", &testcase);

    //Testcase 1
    if (testcase == 1) {
        printf("TESTCASE 1\n");
        n = 4;
        double A[] = {1, 2, 3, 4, 2, 1, 0, 3, 3, 0, 1, 2, 4, 3, 2 ,1};
        double B[] = {1, 0, 2, 1, 0, 1, 1, 2, 2, 1, 0, 1, 1, 2, 1, 0};

        double *C_school = allocate_matrix(n);
        Schoolbook_Multiply(A, n, B, n, C_school, n, n);
        double *C_strassen = Strassen_Multiply(A, B, n, cutoff);

        print_matrix("Schoolbook result: ", C_school, n);
        print_matrix("Strassen result: ", C_strassen, n);

        free_matrix(C_school);
        free_matrix(C_strassen);
        return 0;
    }

    //Testcase 2
    if (testcase == 2) {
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

        Schoolbook_Multiply(A, n, B, n, C_school, n, n);
        double* C_strassen = Strassen_Multiply(A, B, n, cutoff);

        printf("TESTCASE 2\n");
        print_matrix("Schoolbook result: ", C_school, n);
        print_matrix("Strassen result: ", C_strassen, n);

        free_matrix(A);
        free_matrix(B);
        free_matrix(C_school);
        free_matrix(C_strassen);
        return 0;
    }

    //Testcase 3
    if (testcase == 3) {
        printf("Enter the dimensions of the square matrix n: ");
        if (scanf("%d", &n) != 1 || n <= 0) {
            printf("Not valid!");
            return 1;
        }

        double* A = allocate_matrix(n);
        double* B = allocate_matrix(n);
        double* C_school = allocate_matrix(n);

        printf("TESTCASE 3\n");
        srand((unsigned int) time(NULL));
        random_matrix(A, n);
        random_matrix(B, n);
        
        Schoolbook_Multiply(A, n, B, n, C_school, n, n);
        double* C_strassen = Strassen_Multiply(A, B, n, cutoff);
        double max_diff = max_abs_diff(C_school, C_strassen, n);

        printf("Max absolute difference: %.2e\n", max_diff);
        printf("Status: %s (tolerance = %.2e)\n", (max_diff <= EPS) ? "PASS" : "FAIL", EPS);
    
        free_matrix(A);
        free_matrix(B);
        free_matrix(C_school);
        free_matrix(C_strassen);
        return 0;
    }
    
    //Testcase 4
    if (testcase == 4) {
        int sizes[] = {64, 128, 256, 512, 1024};
        int num_sizes = sizeof(sizes) / sizeof(sizes[0]);
        int bench_cutoff = 64;
        srand(42);

        printf("Testcase 4: \n");
        printf("------------------------------------------------------------------\n");
        printf("%-8s | %-15s | %-15s | %-10s\n", "Size (n)", "Schoolbook (s)", "Strassen (s)", "Speedup");
        printf("------------------------------------------------------------------\n");
    
        for (int k = 0; k < num_sizes; k++) {
            int sz = sizes[k];
            double* A = allocate_matrix(sz);
            double* B = allocate_matrix(sz);
            double* C_school = allocate_matrix(sz);

            random_matrix(A, sz);
            random_matrix(B, sz);

            //Schoolbook time
            clock_t start = clock();
            Schoolbook_Multiply(A, sz, B, sz, C_school, sz, sz);
            clock_t end = clock();
            double time_school = (double)(end - start) / CLOCKS_PER_SEC;
        
            //Strassen time
            start = clock();
            double* C_strassen = Strassen_Multiply(A, B, sz, bench_cutoff);
            end = clock();
            double time_strassen = (double)(end - start) / CLOCKS_PER_SEC;

            double speedup = (time_strassen > 0.0) ? (time_school / time_strassen) : 0.0;
            printf("%-8d | %-15.6f | %-15.6f | %-9.2f\n", sz, time_school, time_strassen, speedup);
        
            free_matrix(A);
            free_matrix(B);
            free_matrix(C_school);
            free_matrix(C_strassen);
        }
        printf("------------------------------------------------------------------\n");
        return 0;
    }
}