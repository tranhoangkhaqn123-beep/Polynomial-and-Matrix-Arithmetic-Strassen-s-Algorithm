# Polynomial-and-Matrix-Arithmetic-Strassen-s-Algorithm

# 1. Project Overview

- Course code: DASA240179E_01FIE

- Instructor: Huỳnh Xuân Phụng

- Team member: Trần Hoàng Kha - Student ID: 25110027 - Github: https://github.com/tranhoangkhaqn123-beep

My final project for the Data Structures and Algorithms course is "Polynomial and Matrix Arithmetic: Strassen's Algorithm" written in the C programming language, this project implements the multiplication of two square matrices using two different methods: the standard "schoolbook" approach (the conventional method taught in Linear Algebra, involving the systematic multiplication of rows and columns) and Strassen's algorithm, which reduces computational complexity through clever recursive decomposition.

# 2. Complexity analysis

**Schoolbook**

```text
Matrix A = (a11  a12  a13  a14)      Matrix B = (b11  b12  b13  b14)
           (a21  a22  a23  a24)                 (b21  b22  b23  b24)
           (a31  a32  a33  a34)                 (b31  b32  b33  b34)
           (a41  a42  a43  a44)                 (b41  b42  b43  b44)

C = A x B = (c11  c12  c13  c14)
            (c21  c22  c23  c24)
            (c31  c32  c33  c34)
            (c41  c42  c43  c44)
```
Where:

```text
c11 = a11 * b11 + a12 * b21 + a13 * b31 + a14 * b41
c12 = a11 * b12 + a12 * b22 + a13 * b32 + a14 * b42
c13 = a11 * b13 + a12 * b23 + a13 * b33 + a14 * b43
c14 = a11 * b14 + a12 * b24 + a13 * b34 + a14 * b44

c21 = a21 * b11 + a22 * b21 + a23 * b31 + a24 * b41
c22 = a21 * b12 + a22 * b22 + a23 * b32 + a24 * b42
c23 = a21 * b13 + a22 * b23 + a23 * b33 + a24 * b43
c24 = a21 * b14 + a22 * b24 + a23 * b34 + a24 * b44

c31 = a31 * b11 + a32 * b21 + a33 * b31 + a34 * b41
c32 = a31 * b12 + a32 * b22 + a33 * b32 + a34 * b42
c33 = a31 * b13 + a32 * b23 + a33 * b33 + a34 * b43
c34 = a31 * b14 + a32 * b24 + a33 * b34 + a34 * b44

c41 = a41 * b11 + a42 * b21 + a43 * b31 + a44 * b41
c42 = a41 * b12 + a42 * b22 + a43 * b32 + a44 * b42
c43 = a41 * b13 + a42 * b23 + a43 * b33 + a44 * b43
c44 = a41 * b14 + a42 * b24 + a43 * b34 + a44 * b44
```

Time Complexity Analysis:

There are a total of n^2 elements in the resultant matrix, and each element requires n multiplications and (n - 1) additions. The total number of operations for the entire matrix is:

```text
n^2 * (n + (n - 1)) = n^2 * (2n - 1) = 2n^3 - n^2
```

So the final time complexity is **O(n^3)**.

**Strassen**
```text
A = (A11   A12)      B = (B11   B12)      C = A x B = (C11   C12)
    (A21   A22)          (B21   B22)                  (C21   C22)
```

Where (similarly for B and C):

```text
A11 = (a11  a12)    A12 = (a13  a14)
      (a21  a22)          (a23  a24)

A21 = (a31  a32)    A22 = (a33  a34)
      (a41  a42)          (a43  a44)
```

Formulas for the 7 intermediate matrices (M1 to M7) and the result matrix C:

```text
M1 = (A11 + A22) * (B11 + B22)
M2 = (A21 + A22) * B11
M3 = A11 * (B12 - B22)
M4 = A22 * (B21 - B11)
M5 = (A11 + A12) * B22
M6 = (A21 - A11) * (B11 + B12)
M7 = (A12 - A22) * (B21 + B22)

C11 = M1 + M4 - M5 + M7
C12 = M3 + M5
C21 = M2 + M4
C22 = M1 - M2 + M3 + M6
```

Time Complexity Analysis:

In Strassen's algorithm, multiplying two n x n matrices is divided into 7 recursive multiplications of size (n/2) x (n/2) and 18 matrix additions/subtractions of size (n/2) x (n/2). Since adding or subtracting two (n/2) x (n/2) matrices takes O(n^2) time, the recurrence relation is:

```text
T(n) = 7T(n/2) + O(n^2)
```

Using the Master Theorem: (`T(n) = aT(n/b) + f(n)`), we have:

- a = 7 (number of recursive sub-problems)
- b = 2 (factor by which the sub-problem size is reduced)
- f(n) = O(n^2) (cost of dividing and combining sub-matrices)

Comparing f(n) with n^(log_b(a)):

```text
n^(log_b(a)) = n^(log2(7)) ≈ n^2.807
```

Since f(n) = O(n^2) grows slower than n^(log2(7)), Case 1 of the Master Theorem applies. Therefore, the final time complexity is:

```text
T(n) = O(n^log2(7)) ≈ O(n^2.807)
```

So the final time complexity is **O(n^2.807)**.

# 3. Project structure

Throughout the 4-week project, I divided the program into 4 main modules.
- Module 1 (Matrix Utilities): In this module, I choose to store every n * n matrix as a contiguous 1D double array in row-major order, accessing element (i, j) through i * stride + j instead of using 2D pointer array. I divided the module into seven utility functions across three groups-memory management(allocate_matrix, free_matrix), zero-padding to powers of two(next_power_of_two, pad_matrix, unpad_matrix), and matrix-arithmetic(add_matrix, sub_matrix), so that both the Schoolbook and Strassen modules share a single, consistent data representation

- Module 2 (Schoolbook Multiply): This module implements the standard iterative matrix multiplication algorithm using a single function: Schoolbook_Multiply. It serves two purposes in this project: acting as a reliable baseline oracle to verify Strassen's output, and handling the base case once recursive sub-matrices become small enough to stop dividing

- Module 3 (Strassen Multiply): In this module, I implemented Strassen's divide-and-conquer matrix multiplication algorithm by reusing the utilities from Module 1 and the baseline solver forom Module 2. I divided the module into two functions: Strassen_Multiply(a public wrapper function that handles padding and input validation so callers can multiply matrices of any size n * n), and Strassen_recursive(an internal recursive function that performs the divide-and-conquer logic on power-of-two matrices)

- Module 4 (Benchmark & Test Harness): Finally, this main.c is the place where I will test all 4 testcases.

# 4. Testcases and results

All four test cases are implemented and executed interactively through the console menu in main.c

1. **Testcase 1:** Comparison with hand-trace
- Purpose: Verify the mathematical correctness of both Schoolbook_Multiply and Strassen_Multiply on a small matrix (n = 4) by comparing the program output against a manual hand calculation.
- Explanation: Two 4 × 4 matrices are entered into the program and multiplied using both algorithms. The resulting matrices are printed side-by-side (one after another) in the terminal so they can be checked element-by-element against the hand-traced solution.
- How the result is demonstrated: Both algorithms produce identical 4 × 4 output matrices that match the manual calculation exactly (PASSED).
  + Hand-trace worksheet: `img/Small_Hand_Trace.png`
  + Program output: `img/Testcase_1_Output.png`

2. **Testcase 2:** Edge, special cases
- Purpose: Ensure the program handles boundary conditions, special matrix properties, and arbitrary dimensions safely without crashing, producing wrong results, or causing memory errors.
- Explanation: This testcase covers six sub-cases:
  + Identity Matrix (A × I = A): Verifies that multiplying any square matrix by the identity matrix leaves the original matrix unchanged.
  + Zero Matrix (A × 0 = 0): Verifies that multiplying by a zero matrix produces a matrix filled entirely with zeros.
  + Zero Dimension (n = 0): Verifies that input validation handles empty/zero-sized matrices cleanly and exits without invalid memory allocation or crashes.
  + Single Element (n = 1): Verifies the smallest non-trivial base case where Strassen's recursion stops immediately and returns the scalar product.
  + Non-Power-of-2 Dimension: Verifies that next_power_of_two, pad_matrix, and unpad_matrix work properly so Strassen's algorithm supports arbitrary n * n matrices.
  + All Duplicate Elements: Verifies that matrices where all elements have the same value compute accurately without accumulation or rounding errors between the two algorithms.
- How the result is demonstrated: Each sub-case is captured in a separate terminal screenshot in `img/` (`Testcase_2(Identity + zero)`, `Testcase_2(n = 0, n = 1)`, and `Testcase_2(non-power-of-2 + all-duplicate)`), confirming that both algorithms return the expected output and handle n = 0 safely (PASSED).

3. **Testcase 3:** Large scale input
- Purpose: Verifies numerical correctness at scale under full recursion (cutoff = 1), ensuring that floating-point rounding across repeated Strassen additions/subtractions stays within the tolerance threshold EPS = 1e-6.
- Explanation: The program generates and multiplies large square matrices using both Schoolbook and Strassen's algorithms, confirming that the recursive decomposition and intermediate allocations scale cleanly without stack overflow, crashes, or discrepancies between the two outputs.
- How the result is demonstrated: The terminal output captured in `img/Testcase_3_Output` shows both algorithms completing successfully with matching results (PASSED).

4. **Testcase 4:** Benchmark
- Purpose: Measure and compare the real-world execution time of Schoolbook_Multiply and Strassen_Multiply across increasing matrix sizes (n * n), and empirically identify the crossover point where Strassen outperforms Schoolbook.
- Explanation: The benchmark measures runtime for both algorithms as n grows. For small matrices, Strassen is slower due to recursion overhead, dynamic allocation of temporary sub-matrices, additional matrix additions/subtractions, and zero-padding. As n grows larger, Strassen's lower asymptotic complexity (O(n^2.807) vs O(n^3)) begins to dominate.
- **How the result is demonstrated:** The benchmark output is recorded in `img/Testcase_4_Benchmark`, showing that the empirical crossover point lies in the range 256 < n <= 512.

# 5. How to Build and Run
Open **PowerShell** and run the following commands:

```powershell
cd D:\DSA\Polynomial-and-Matrix-Arithmetic-Strassen-s-Algorithm\src
gcc -02 main.c Module_1/Matrix_Utilities.c Module_2/Schoolbook_Multiply.c Module_3/Strassen_Multiply.c -o main.exe -lm
.\main.exe
```

The path used in the cd command may vary, depending on where you have saved your files—specifically, which folder or hard drive they are located in. 

# 6. Limitations

While both algorithms function correctly across all tested scenarios, the current implementation has several practical limitations:

- Heap allocation overhead: Strassen_recursive allocates and frees multiple temporary sub-matrices dynamically at each recursion level, which adds noticeable runtime overhead and slows down small-to-medium inputs.

- Extra memory from zero-padding: For matrix sizes that are not powers of two, padding up to the next power of two (`next_power_of_two`) can waste significant memory in the worst case, padding slightly above 2^k up to 2^(k+1)

- Floating-point rounding error: Repeated matrix additions and subtractions in Strassen's algorithm can accumulate minor floating-point inaccuracies compared to the standard Schoolbook approach.

- Single-threaded execution: All computations run sequentially on a single CPU thread without multithreading or SIMD optimizations.

# 7. Conclusion

This project successfully implements and compares the classical Schoolbook (O(n ^ 3)) and Strassen (O(n ^ 2.807)) matrix multiplication algorithms in C using a clean 4-module architecture with contiguous 1D row-major matrix storage and zero-padding for arbitrary matrix sizes.

- Correctness: Testcases 1–3 verify that Strassen's algorithm produces the same results as both manual hand-tracing and the Schoolbook baseline across standard, edge and large scale inputs.

- Performance: Testcase 4 confirms that although Strassen has better asymptotic complexity, constant-factor overhead makes Schoolbook faster for smaller inputs. The empirical crossover point is 256 < n <= 512

- Future improvements: Adding a tuned hybrid threshold (switching from Strassen recursion to Schoolbook once sub-matrices fall below the crossover size) and reducing repeated heap allocations inside recursive calls can further improve practical performance.