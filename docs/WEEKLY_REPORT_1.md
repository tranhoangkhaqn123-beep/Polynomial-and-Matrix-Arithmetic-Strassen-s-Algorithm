## Summary of What I Did This Week

This week, I completed the following tasks:

- Introduced and explained the standard matrix multiplication method and its limitations in programming.
- Introduced and explained Strassen's algorithm.
- Built a plan map to write the program and executed test cases.
- Hand-traced a small example using both the standard method and Strassen's algorithm.

---

### 1. Standard (Schoolbook) Method

Matrix multiplication is a basic operation in Linear Algebra. To multiply two matrices in the order A x B, the number of columns in matrix A must equal the number of rows in matrix B.

If matrix A has dimensions m x n (m rows, n columns) and matrix B has dimensions n x p (n rows, p columns), the resulting matrix C will have dimensions m x p.

**Multiplication Rule:** Multiply each row of the left matrix by each column of the right matrix:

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

**Time Complexity Analysis:**

There are a total of n^2 elements in the resultant matrix, and each element requires n multiplications and (n - 1) additions. The total number of operations for the entire matrix is:

```text
n^2 * (n + (n - 1)) = n^2 * (2n - 1) = 2n^3 - n^2
```

So the final time complexity is **O(n^3)**.

---

### 2. Strassen's Algorithm

Strassen's algorithm (1969) uses the **Divide and Conquer** approach to reduce the number of recursive sub-matrix multiplications. Instead of 8 multiplications and 4 additions, Strassen uses only **7 multiplications** (and 18 additions/subtractions), reducing the time complexity from **O(n^3)** to **O(n^log2(7)) ≈ O(n^2.807)**.

**Multiplication Rule:** Given two 4 x 4 matrices, we divide each matrix into four 2 x 2 sub-matrices:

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

**Time Complexity Analysis:**

In Strassen's algorithm, multiplying two n x n matrices is divided into 7 recursive multiplications of size (n/2) x (n/2) and 18 matrix additions/subtractions of size (n/2) x (n/2). Since adding or subtracting two (n/2) x (n/2) matrices takes O(n^2) time, the recurrence relation is:

```text
T(n) = 7T(n/2) + O(n^2)
```

Using the **Master Theorem** (`T(n) = aT(n/b) + f(n)`), we have:

- a = 7 (number of recursive sub-problems)
- b = 2 (factor by which the sub-problem size is reduced)
- f(n) = O(n^2) (cost of dividing and combining sub-matrices)

Comparing f(n) with n^(log_b(a)):

```text
n^(log_b(a)) = n^(log2(7)) ≈ n^2.807
```

Since f(n) = O(n^2) grows slower than n^(log2(7)), **Case 1 of the Master Theorem** applies. Therefore, the final time complexity is:

```text
T(n) = O(n^log2(7)) ≈ O(n^2.807)
```

---

### 3. Plan Map

#### a. Data Structure & Modular Architecture

To keep the program clean, fast, and easy to debug, the implementation is divided into 4 main modules using a **1D flat array** (`data[i * n + j]`) to represent `n x n` matrices (improving CPU cache locality compared to 2D pointer arrays):

```text
+-------------------------------------------------------------------+
|                   Module 4: Benchmark & Test Harness              |
|  - Verifies Strassen output vs. Schoolbook output                 |
|  - Measures runtime for n = 64, 128, 256, 512, 1024               |
|  - Finds empirical crossover point across different cutoff sizes  |
+---------------------------------+---------------------------------+
                                  |
                 +----------------+----------------+
                 v                                 v
+---------------------------------+ +-------------------------------+
| Module 2: Schoolbook Multiply   | | Module 3: Strassen Multiply   |
| - Triple nested loop O(n^3)     | | - Base case: n <= cutoff      |
| - Used as baseline & base case  | | - 7 recursive multiplications |
+----------------+----------------+ +---------------+---------------+
                 |                                  |
                 +----------------+-----------------+
                                  v
+-------------------------------------------------------------------+
|                   Module 1: Matrix Utilities                      |
|  - allocate_matrix() / free_matrix() : Memory management          |
|  - pad_matrix() / unpad_matrix()     : Zero-padding to 2^k size   |
|  - add_matrix() / sub_matrix()       : Element-wise O(n^2) ops    |
+-------------------------------------------------------------------+
```

#### b. 4-Week Implementation Roadmap

* **Week 1 (Understand & Plan):** Restate problem; design data structure and modular plan map; hand-trace a 4 x 4 example for both methods; map to syllabus (Divide & Conquer, Master Theorem).
* **Week 2 (Core Implementation):** Implement schoolbook_multiply, zero-padding utilities, and recursive strassen_multiply with a configurable base-case cutoff; write unit tests matching the Week 1 hand-trace; draft complexity derivation.
* **Week 3 (Benchmarking & Optimization):** Run benchmarks on sizes 64, 128, 256, 512, 1024; locate the empirical crossover point; test edge/adversarial cases; test memory optimization (reusing pre-allocated buffers vs. dynamic allocation per recursion call).
* **Week 4 (Final Report & Defense Prep):** Complete final report (including numerical stability and cache overhead analysis); finalize AI usage log; prepare defense Q&As and live code-modification walkthrough.

#### c. Planned Test Cases

TestCase 1: At least one small hand-traceable example i verify by hand and compare to my program's output (I will compare with the hand-trace example i did in this week)

TestCase 2: Empty matrix (`n = 0`), single element (`n = 1`), non-power-of-2 sizes (`n = 3, 5, 65` to test zero-padding), identity matrix, zero matrix, and all-duplicate matrices.

TestCase 3: At least one large-scale input demonstrating the performance characteristics discussed above

TestCase 4: Benchmark both on matrices of size 64, 128, 256, 512, 1024 (pad to powers of two as needed).

#### D. Syllabus Alignment

* **Divide & Conquer:** Splitting matrices into quadrants, solving 7 recursive sub-problems, and combining sub-results
* **Recurrence & Asymptotic Analysis:** Modeling runtime via `T(n) = 7T(n/2) + O(n^2)` and solving with the Master Theorem to obtain `O(n^2.807)`
* **Algorithm Engineering:** Evaluating recursion overhead, memory allocation cost, and cache behavior to explain why the empirical crossover point occurs much higher than `n = 2`
