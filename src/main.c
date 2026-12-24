#include "Module_1/Matrix_Utilities.h"
#include "Module_2/Schoolbook_Multiply.h"
#include "Module_3/Strassen_Multiply.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <windows.h>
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

//Timer
static double get_time_sec(void) {
    LARGE_INTEGER freq, counter;
    QueryPerformanceFrequency(&freq);
    QueryPerformanceCounter(&counter);
    return (double)counter.QuadPart / (double)freq.QuadPart;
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
        int repeats[] = {20, 10, 5, 3, 3};
        int num_sizes = sizeof(sizes) / sizeof(sizes[0]);
        int bench_cutoff = 64;
        srand(42);

        printf("Testcase 4: \n");
        printf("------------------------------------------------------------------\n");
        printf("%-8s | %-5s | %-14s | %-14s | %-9s | %-10s\n", "Size (n)", "Runs", "Schoolbook (s)", "Strassen (s)", "Speedup", "Faster");
        printf("---------------------------------------------------------------------------\n");
    
        for (int k = 0; k < num_sizes; k++) {
            int sz = sizes[k];
            int runs = repeats[k];
            double* A = allocate_matrix(sz);
            double* B = allocate_matrix(sz);
            double* C_school = allocate_matrix(sz);

            random_matrix(A, sz);
            random_matrix(B, sz);

            // Warmup 1 lan de on dinh cache truoc khi do
            Schoolbook_Multiply(A, sz, B, sz, C_school, sz, sz);
            double* warmup = Strassen_Multiply(A, B, sz, bench_cutoff);
            free_matrix(warmup);

            // Do thoi gian trung binh Schoolbook
            double total_school = 0.0;
            for (int r = 0; r < runs; r++) {
                double t0 = get_time_sec();
                Schoolbook_Multiply(A, sz, B, sz, C_school, sz, sz);
                double t1 = get_time_sec();
                total_school += (t1 - t0);
            }
            double time_school = total_school / runs;

            // Do thoi gian trung binh Strassen
            double total_strassen = 0.0;
            for (int r = 0; r < runs; r++) {
                double t0 = get_time_sec();
                double* C_strassen = Strassen_Multiply(A, B, sz, bench_cutoff);
                double t1 = get_time_sec();
                total_strassen += (t1 - t0);
                free_matrix(C_strassen);
            }
            double time_strassen = total_strassen / runs;

            double speedup = (time_strassen > 0.0) ? (time_school / time_strassen) : 0.0;
            char speedup_str[16];
            snprintf(speedup_str, sizeof(speedup_str), "%.2fx", speedup);

            const char* faster = (time_strassen < time_school) ? "Strassen" : (time_school < time_strassen) ? "Schoolbook" : "Tie";

            printf("%-8d | %-5d | %-14.6f | %-14.6f | %-9s | %-10s\n", sz, runs, time_school, time_strassen, speedup_str, faster);

            free_matrix(A);
            free_matrix(B);
            free_matrix(C_school);
        }
        printf("-------------------------------------------------------------------------\n");
        return 0;
    }
}