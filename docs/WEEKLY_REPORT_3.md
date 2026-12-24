## Summary of what I did this week

This week, I completed the following tasks:

- Complete all four test cases (Update Testcase 1: provide fixed input data as hand-trace and build Testcase 2, 3 and 4).
- Determine the actual crossover point.
- Write WEEKLY_REPORT_3 and my teach-back session.

---

### 1. Explanation of All Test Cases

Testcase 1, Testcase 2, and Testcase 3 use `cutoff = 1` to force full Strassen recursion down to the base case, while Testcase 4 uses `bench_cutoff = 64`.

#### a. Testcase 1: Comparison with Hand-Trace
- **How it works:** Instead of manual input data like last week, it uses the fixed `4 * 4` matrices `A` and `B` from the Week 1 hand-trace, calls `Schoolbook_Multiply` and `Strassen_Multiply(A, B, n, cutoff)` with `cutoff = 1`, and prints both result matrices side by side via `print_matrix()`.
- **Purpose:** Serves as the baseline sanity check confirming that the C implementation reproduces the exact manually computed output before running larger or automated tests.

#### b. Testcase 2: Edge & Special Cases
- **How it works:** Prompts the user for matrix dimension `n`. If `n <= 0`, it prints `"Not valid!"` and exits with status `1`. Otherwise, it allocates `A`, `B`, and `C_school`, reads custom values via `input_matrix()`, executes both `Schoolbook_Multiply` and `Strassen_Multiply(A, B, n, cutoff)` with `cutoff = 1`, and prints both outputs for inspection.
- **Purpose:** Tests input validation, zero-padding/unpadding on non-power-of-two sizes (`pad_matrix` / `unpad_matrix`), and algebraic edge cases (single element, identity matrix, zero matrix, duplicate values). All test cases are shown in `"Testcase_2(Identity + zero).png"`, `"Testcase_2(n = 0, n = 1).png"`, and `"Testcase_2(non-power-of-2 + all-duplicate).png"`.

#### c. Testcase 3 — Large-Scale Input Verification
- **How it works:** Seeds the random generator with `srand((unsigned int) time(NULL))` and fills `A` and `B` with floating-point numbers uniformly sampled in `[-10.0, 10.0]` using `random_matrix()`. It then runs `Schoolbook_Multiply` as the reference oracle and `Strassen_Multiply(A, B, n, cutoff)` with `cutoff = 1`, computes `max_abs_diff(C_school, C_strassen, n)`, and reports `"PASS"` if `max_diff <= EPS` (`1e-6`), otherwise `"FAIL"` (since there are too many numbers in the matrix to compare one by one, using a margin of error is the most reasonable approach).
- **Purpose:** Verifies numerical correctness at scale under full recursion (`cutoff = 1`), ensuring that floating-point rounding across repeated Strassen additions/subtractions stays within the tolerance threshold `EPS = 1e-6`.

#### d. Testcase 4 — Performance Benchmark
- **How it works:** Fixes the random seed with `srand(42)` for reproducible input matrices across `sizes[] = {64, 128, 256, 512, 1024}` with repetition counts `repeats[] = {20, 10, 5, 3, 3}` and `bench_cutoff = 64`. Before timing each size, it executes 1 warmup call for both algorithms. It then measures total time using `get_time_sec()` (`QueryPerformanceCounter` / `QueryPerformanceFrequency`), computes the average runtime per call, calculates `speedup = time_school / time_strassen`, and prints a formatted table with `Size (n)`, `Runs`, `Schoolbook (s)`, `Strassen (s)`, `Speedup`, and `Faster`.
- **Purpose:** Measures practical runtime across the required power-of-two matrix sizes to determine the empirical crossover point where Strassen begins to outperform Schoolbook on this machine.

---

### 2. Why Testcase 4 Had to Be Updated

During Week 3, Testcase 4 went through several revisions to eliminate measurement noise and improve readability:

1. **Switched to `QueryPerformanceCounter`:** Standard `clock()` resolution is too coarse for small matrices (`n = 64` finishes in ~`0.1 ms`), producing unstable or zero readings. `QueryPerformanceCounter` provides sub-microsecond resolution on Windows.
2. **Added warmup runs and fixed random seed (`srand(42)`):** Running each algorithm once before timing warms up CPU caches and avoids cold-start bias, while `srand(42)` ensures both algorithms are compared on identical input data across repeated tests.
3. **Used size-dependent repetitions and increased `n = 1024` from `1` to `3` runs:** Small sizes (`64, 128, 256`) are easily skewed by OS scheduling jitter, so repeating them `20, 10, 5` times produces stable averages.
4. **Fixed table alignment and added the `Faster` column:** The initial header width mismatched the row widths and `%-9.2fx` left extra spaces between the number and `x`. Using `snprintf` for `speedup_str` and adding a `Faster` column (`Strassen` / `Schoolbook` / `Tie`) makes the output immediately clear for reporting.

---

### 3. Benchmark Results & Crossover Point

| Size (`n`) | Runs | Schoolbook (s) | Strassen (s) | Speedup (`Schoolbook / Strassen`) | Faster |
| :---: | :---: | :---: | :---: | :---: | :--- |
| 64 | 20 | 0.000113 | 0.000149 | 0.75x | Schoolbook |
| 128 | 10 | 0.000771 | 0.001019 | 0.76x | Schoolbook |
| 256 | 5 | 0.005943 | 0.005994 | 0.99x | Schoolbook |
| 512 | 3 | 0.048576 | 0.044484 | 1.09x | Strassen |
| 1024 | 3 | 0.493340 | 0.374602 | 1.32x | Strassen |

**Where Strassen Starts Being Faster (Crossover Point):**
In this implementation (`bench_cutoff = 64`, `gcc -O2`), the empirical crossover point lies in the interval **`256 < n <= 512`**:
- For **`n = 64`** (`0.75x`) and **`n = 128`** (`0.76x`), `Schoolbook_Multiply` is clearly faster.
- At **`n = 256`** (`0.99x`), both algorithms are virtually tied (`0.005943 s` vs. `0.005994 s`).
- Starting at **`n = 512`**, `Strassen_Multiply` clearly overtakes `Schoolbook_Multiply` (`1.09x`) and widens its advantage at **`n = 1024`** (`1.32x`).

---

### 4. Complexity Analysis (Empirical vs. Theoretical)

#### a. Time Complexity
- **Schoolbook (`Schoolbook_Multiply`):** Three nested `i-j-k` loops perform n^3 multiplications and n^3 - n^2 additions, giving **O(n^3)**. Each time n doubles, runtime should scale by roughly 2^3 = 8x.
  - Check against measured data: `64 -> 128` (`0.000113 -> 0.000771`, `6.8x`), `128 -> 256` (`0.000771 -> 0.005943`, `7.7x`), `256 -> 512` (`0.005943 -> 0.048576`, `8.2x`), `512 -> 1024` (`0.048576 -> 0.493340`, `10.2x`). The measured ratios closely track the theoretical `8x` curve, with the jump to `10.2x` at `n = 1024` reflecting CPU cache pressure and memory bandwidth limits.
- **Strassen (`strassen_recursive`):** Divides an `n x n` problem into 7 recursive sub-problems of size `n/2` plus 18 additions/subtractions taking `O(n^2)`:
  `T(n) = 7T(n/2) + O(n^2) => T(n) = O(n^log2(7)) ≈ O(n^2.807)`
  Each time n doubles, the dominant asymptotic term scales by roughly `7x` instead of `8x`.
  - Check against measured data: `512 -> 1024` scales from `0.044484 s` to `0.374602 s` (`8.4x`), still slightly above the theoretical `7x` because of memory allocation overhead and cache pressure at `n = 1024`, though it already beats Schoolbook's scaling (`10.2x`) over the same step.

#### b. Space Complexity & Constant-Factor Overhead
- **Schoolbook:** **O(1)** auxiliary space (aside from the output matrix `C`), sequential row-major access via local `a_ij`, very friendly to CPU caches and compiler optimization.
- **Strassen:** Each recursive level allocates 9 temporary `(n/2) x (n/2)` matrices (`M1-M7`, `T1`, `T2`) via `allocate_matrix` and frees them afterward. Summing across active stack frames along a single recursive path gives:
  `Sum(k = 1 to log2(n)) of 9 * (n / 2^k)^2 = 9n^2 * Sum(k = 1 to log2(n)) of (1 / 4^k) < 3n^2 => O(n^2)`
  Despite `O(n^2)` auxiliary space, repeated `malloc`/`free` calls and 18 `O(n^2)` matrix additions/subtractions introduce large constant factors that dominate when `n <= 256`.

---

### 5. Syllabus Alignment

- **Divide & Conquer:** Demonstrated empirically how `T(n) = 7T(n/2) + O(n^2)` trades extra additions and recursion overhead for fewer recursive multiplications, overtaking `O(n^3)` at `256 < n <= 512` (`bench_cutoff = 64`).
- **Complexity & Recurrence Analysis:** Verified asymptotic growth factors directly against measured runtimes (Schoolbook closely matching `~8x` per doubling, Strassen's `8.4x` scaling beating Schoolbook's `10.2x` at `512 -> 1024`) and derived the `O(n^2)` auxiliary space bound of `strassen_recursive`.
- **Algorithm Engineering & Testing:** Built a reproducible benchmark harness (`QueryPerformanceCounter`, warmup, fixed seed, variable repetitions) alongside edge-case (`Testcase 2`) and numerical-accuracy (`Testcase 3`, `EPS = 1e-6`) checks.

---

### Plan for Week 4

- Finalize the full project report (complete complexity analysis, limitations, and final benchmark summary).
- Complete the 4-week AI Usage Log and personal reflection.
- Prepare 10 defense Q&As and practice live code-modification walkthroughs.


### Main commits
- Commit 479fb29: Add Testcase 2 and menu test commit vào lúc 00:08, 20th Dec, 2026
- Commit c778363: Add Testcase 3 and change format of Testcase 1(provide fixed input data as hand-trace) commit vào lúc 21:37, 22nd Dec, 2026
- Commit 19fb311: Add Testcase 4 commit vào lúc 11:25, 23rd Dec, 2026
- Commit f630d91: Update Testcase 4 commit vào lúc 15:36, 24nd Dec, 2026



