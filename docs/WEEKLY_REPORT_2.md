 ## Summary what I did this week

 This week, I completed the following tasks:

 - Edit WEEKLY_REPORT_1.md as per the instructor's instructions, changing "executed test cases" to "planned test cases."
 - Finalize the core codebase for the program, incorporating the 4 modules developed during WEEK 1.
 - Successfully executed TestCase 1, with output that matches exactly the results I hand-traced during WEEK 1.
 - Explain the code written for the program, demonstrate how the program functions.

For each module, I have separated the code into two files: a .h file that functions as a header (library) and a .c file that contains the main implementation for that module.
### Module 1: Matrix Utilities

In this module, I chose to store every n * n matrix as a contiguous 1D double* array in row-major order, accessing element $(i, j)$ through i * stride + j instead of using a 2D pointer array (double*). I divided the module into seven utility functions across three groups—memory management, zero-padding to powers of two, and matrix arithmetic—so that both the schoolbook and Strassen modules share a single, consistent data representation.

# a. Memory Management

+ **allocate_matrix(int n):** is responsible for dynamically allocating memory for an n * n matrix and returning a double* pointer. It first checks whether n <= 0 and returns NULL for invalid dimensions; otherwise, it calls malloc((size_t) n * n * sizeof(double)) and exits safely with EXIT_FAILURE if the allocation fails. I chose a single contiguous allocation because it improves cache locality, simplifies freeing, and avoids integer overflow when computing the byte size through the (size_t) cast.

+ **free_matrix(double* mat):** releases the heap memory allocated for a matrix once it is no longer needed. It checks whether mat == NULL before calling free(mat). Including this guard keeps memory cleanup safe and prevents accidental crashes when freeing matrices across Strassen's recursive calls.

# b. Zero-Padding to Powers of Two

+ **next_power_of_two(int n):** calculates the smallest power of two that is greater than or equal to n. It returns 1 when n <= 1, and otherwise repeatedly doubles power starting from 1 until power >= n. This function is necessary because standard Strassen's algorithm splits matrices in half at each recursive step, which requires dimensions to be a power of two.

+ **pad_matrix(const double* before, int n, int padded_n):** expands an arbitrary n * n matrix into a larger padded_n × padded_n matrix. It allocates the new matrix, fills the entire buffer with zeros using memset, and copies the original elements into the top-left corner. Padding with zeros allows Strassen's algorithm to handle any matrix size without changing the mathematical result, since added zeros contribute nothing to the dot products.

+ **unpad_matrix(const double* after, int padded_n, int n):** performs the reverse operation after multiplication finishes. It allocates an n * n matrix and copies only the top-left n * n region from the padded matrix after. This restores the final output back to the exact original dimensions by discarding the temporary zero-padded rows and columns.

# c. Matrix Addition and Subtraction

+ **add_matrix(const double* A, int sizeA, const double* B, int sizeB, double* C, int sizeC, int n)** computes the element-wise sum $C = A + B$ over an n * n region in O(n^2) time. Instead of assuming all three matrices share the same width, it accepts separate row strides (sizeA, sizeB, and sizeC). This design allows Strassen's algorithm to add quadrants directly inside larger parent matrices without allocating extra memory or copying sub-matrices first.

+ **sub_matrix(const double* A, int sizeA, const double* B, int sizeB, double* C, int sizeC, int n)** computes the element-wise difference C = A - B over an n * n region in O(n^2) time using the same stride-based approach as add_matrix. Together, these two arithmetic functions eliminate redundant copying and keep memory overhead low during recursion.


### Module 2: Schoolbook Multiply

This module implements the standard iterative matrix multiplication algorithm using a single function, **Schoolbook_Multiply(const double* A, int sizeA, const double* B, int sizeB, double* C, int sizeC, int n)**. It serves two purposes in the project: acting as a reliable baseline oracle to verify Strassen's output, and handling the base case once recursive sub-matrices become small enough to stop dividing.

The function begins by checking for invalid arguments (!A || !B || !C || n <= 0) and returning early if any check fails. It then explicitly initializes the n * n region of the output matrix C to 0.0 to guarantee that previous values in memory do not affect the accumulation.

For the multiplication itself, the implementation uses three nested loops in i-j-k order. In the middle loop, it stores A[i * sizeA + j] in a local variable a_ij, and the innermost k loop updates C[i * sizeC + k] += a_ij * B[j * sizeB + k]. Keeping a_ij in a local variable avoids repeated reads of A, and traversing both B and C sequentially across each row improves cache locality in row-major order. Overall, the algorithm runs in O(n^3) time and uses O(1) auxiliary space.

### Module 3: Strassen Multiply

In this module, I implemented Strassen's divide-and-conquer matrix multiplication algorithm by reusing the utilities from Module 1 (Matrix_Utilities.h) and the baseline solver from Module 2 (Schoolbook_Multiply.h). I divided the module into two functions: an internal recursive function that performs the divide-and-conquer logic on power-of-two matrices, and a public wrapper function that handles padding and input validation so callers can multiply matrices of any size n * n

# a. Public Interface

**Strassen_Multiply(const double* A, const double* B, int n, int cutoff):** serves as the entry point of the module declared in Strassen_Multiply.h. It first checks for invalid inputs (!A || !B || n <= 0) and returns NULL if any check fails. It then calculates padded_n = next_power_of_two(n), pads A and B using pad_matrix, and allocates padC with allocate_matrix(padded_n). After invoking strassen_recursive on the padded matrices, it extracts the original n * n output with unpad_matrix, frees padA, padB, and padC via free_matrix, and returns result. Separating padding from recursion keeps the recursive step clean and ensures the algorithm works for arbitrary matrix dimensions

# b. Internal Recursive Core

**strassen_recursive(const double *A, int sizeA, const double* B, int sizeB, double* C, int sizeC, int n, int cutoff):** is declared static so that it stays private to Strassen_Multiply.c. When n <= cutoff || n <= 1, it stops recursing and falls back to Schoolbook_Multiply to avoid unnecessary allocation and call overhead on small sub-matrices. Otherwise, it sets half = n / 2 and defines pointers to the quadrants of A, B, and C directly through pointer arithmetic (A, A + half, A + half * sizeA, and A + half * sizeA + half, and similarly for B and C). Because every helper accepts explicit row strides (sizeA, sizeB, sizeC), this partitioning requires zero extra copying of input or output quadrants

The function then allocates nine half * half matrices using allocate_matrix: seven matrices (M1 through M7) to store the recursive products, and two reusable temporary matrices (T1 and T2) for intermediate sums and differences. It computes M1 through M7 using add_matrix, sub_matrix, and seven recursive calls to strassen_recursive, then combines those seven products into C11, C12, C21, and C22 directly inside the parent matrix C using stride sizeC. Finally, it calls free_matrix on all nine temporary allocations (M1 – M7, T1, T2) before returning so that heap memory does not leak across recursive levels

### Module 4: Benchmark & Test Harness (it is main.c)

Finally, regarding the core functionality: this week, I implemented the main function to handle matrix input and output the results of matrix multiplication using both the Schoolbook and Strassen methods. The output for Test Case 1 is provided in the file "Testcase_1_Output.png".

### Complexity Verification

Since the theoretical derivations (`O(n^3)` for the schoolbook method and `T(n) = 7T(n/2) + O(n^2) = O(n^log2(7))` via the Master Theorem for Strassen) were already established in Week 1, this week I verified how those bounds map directly to the implemented C code:

- The `O(n^3)` baseline maps directly to the three nested `i-j-k` loops in `Schoolbook_Multiply`.
- The `O(n^2)` divide-and-combine term in Strassen's recurrence maps to the calls to `add_matrix` and `sub_matrix` operating on `half * half` quadrants, while pointer arithmetic partitions `A`, `B`, and `C` in `O(1)` time without extra copying.
- The `7T(n/2)` term corresponds directly to the seven recursive calls computing `M1` through `M7`, terminating once `n <= cutoff || n <= 1`.

### AI Errors:

This week, I utilized AI assistance to develop the code for Module 1 and Module 3. Overall, the AI ​​provided significant help, though several errors did arise:

+ First, there were issues with the `#include` directives. Since the `.h` files for each module are located in different directories, simply referencing the filename is insufficient; the full path must be specified. I discovered this when the compiler returned a "cannot open source file..." error while attempting to include the library in `main.c`.

+ Second, there were minor errors in the implementation of Strassen’s algorithm within Module 3. Specifically, the AI ​​made mistakes in the formulas: it confused `A22` with `A12` when calculating `M5`; it incorrectly used `sub_matrix` instead of `add_matrix` for `C22` (causing the algorithm to add `M6` rather than subtract it); and it used `sub_matrix` instead of `add_matrix` for `C11` (resulting in the subtraction of `M7` instead of its addition). I identified these errors after running the program and observing that the output did not match the correct results obtained from the manual trace performed last week.


### Syllabus Alligment

- Divide and Conquer: Implemented in Strassen_Multiply.c through strassen_recursive, which partitions A, B, and C into quadrants, solves 7 recursive sub-problems (M1 through M7), combines the results into C11, C12, C21, and C22, and falls back to Schoolbook_Multiply when n <= cutoff || n <= 1.
- Complexity and Recurrence Analysis: Mapped directly to the implemented code, where Schoolbook_Multiply corresponds to the O(n^3) baseline via its three nested loops, while strassen_recursive executes 7 recursive calls of size n / 2 with O(n^2) matrix additions and subtractions via add_matrix and sub_matrix.
- Data Structures and Memory Management (Supporting Implementation): Implemented in Matrix_Utilities.c using contiguous 1D row-major arrays with explicit stride parameters and zero-padding (next_power_of_two, pad_matrix, unpad_matrix), laying the groundwork to measure the empirical crossover point against Schoolbook_Multiply in Week 3.

### Main commits:
- Commit 90dc3ef: Changed "executed test cases" to "planned test cases" (Dec 13, 2026, 22:03)
- Commit 9ab4782: Complete Matrix_Utilities.c (Module 1) (Dec 15, 2026, 20:58)
- Commit f34b772: Complete Schoolbook_Multiply.c (Module 2) (Dec 15, 2026, 22:10)
- Commit d4df2e7: Complete Strassen_Multiply.c (Module 3) (Dec 16, 2026, 22:53)
- Commit ee4f66d: Fixed an error in Module_3: On line 74, change sub_matrix to add_matrix in the calculation of C11 (Dec 17, 2026, 13:58)(the latest version of Module 3)
- Commit 4da1c27: Complete main.c with Testcase 1 (Dec 17, 2026, 14:20)
- Commit be83ebe: Add an image of Testcase 1 output for comparison  with hand-trace example in WEEK 1 (Dec 17, 2026, 14:27)

In week 3, I will conduct test runs using matrices of sizes 64, 128, 256, 512, and 1024 to determine the actual crossover point, test edge and special cases, and compare the performance of cache reuse versus dynamic allocation at each level of recursion.
