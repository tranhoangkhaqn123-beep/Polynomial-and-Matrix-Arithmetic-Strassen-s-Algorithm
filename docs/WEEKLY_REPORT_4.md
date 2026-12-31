## Summary what I did this week

- Completed the full project report (README.md)
- Completed the 4-week AI Usage Log
- Prepared 10 defense Q&As and practice live code-modification walkthroughs.
- Show personal reflection in teach-back session (TEACH_BACK_SESSION.md)
- Updated the image of Testcase 1 (Testcase_1_Output.png)
- Configure Git to use your student email for commits

# 1. 4-Week AI Usage Log

**WEEK 1**

***Prompt***

-Hãy giải thích giúp tôi một cách dễ hiểu về thuật toán Strassen (về cách hoạt động cũng như độ phức tạp của nó)
-Gợi ý giúp tôi xây dựng map plan cũng như các plan test cases dựa vào rubric
-Tại sao nên sử dụng mảng 1 chiều chứ không phải mảng 2 chiều cho ma trận như thông thường

***AI tạo ra***

Gemini provided an easy-to-understand explanation of the Strassen algorithm, covering how it works and its computational complexity. Furthermore, it helped me develop a roadmap and a coding plan, and even suggested a comprehensive, detailed, and accurate set of test cases to implement.

***SV check lại***

I am in agreement with and quite satisfied with the suggestions Gemini provided this week. It offered a very clear explanation of the Strassen algorithm and its computational complexity—approximately O(n^2.807)—while also providing a detailed roadmap and test cases for the coming weeks. Furthermore, it outlined a plan for developing the program, structured into four main components: Matrix Utilities, Schoolbook Multiply, Strassen Multiply, and Benchmark & ​​Test Harness.

**WEEK 2**

***Prompt***

- Dựa vào WEEKLY_REPORT_1.md này, hãy giúp tôi xây dựng Module 1: Matrix_Utilities
- Giải thích giúp tôi mục đích của việc sử dụng hàm int next_power_of_two
- Hãy giúp tôi xây dựng Module 3: Strassen_Multiply
- Thuật toán Strassen có một chút sai sót, bạn hãy kiểm tra bản sửa lại của tôi xem đã đúng chưa?

***AI tạo ra***

Gemini generated complete code functions for the modules I requested, staying strictly aligned with the objectives outlined for Week 1. It provided clear, detailed explanations for the newly created functions and also reviewed the modifications I made to the Strassen algorithm.

***SV check lại***

Aside from a few issues regarding libraries and a slight error in the formula for the Strassen algorithm, I am very satisfied with the assistance the AI ​​provided me this week. It helped with writing code—specifically by clearly and accurately defining the edge cases for program termination—and provided an exceptionally clear and detailed explanation of the purpose of `next_power_of_two`. This was instrumental in helping me verify my program after I made some corrections to the Strassen algorithm.

**WEEK 3**

***Prompt***

- Hãy giúp tôi random ma trận để thực hiện Testcase 3, đồng thời có cách nào để in ra output một cách hợp lý vi ma trận có kích thước lớn để in ra và so sánh thì khá khó khăn.
- Hãy giúp tôi tiến hành thực hiện Testcase 4: Benchmark.
- Tại sao không để cutoff = 128 hay 32, Strassen bắt đầu nhanh hơn Schoolbook khi n > 256 tại sao không để cutoff bằng khoảng đó?
- Theo ảnh output này, kiểm tra xem crossover point sẽ nằm trong khoảng 256 -> 512 đúng chứ

***AI tạo ra***

Gemini has been a great help to me this week in continuing to run test cases for the program; it provided thorough explanations for why specific cutoff values ​​were chosen, while also assisting with program testing and the determination of the crossover point.

***SV check lại***

I am in agreement with and quite satisfied with the suggestions Gemini provided this week. It helped me build `Testcase 3` by generating random floating-point matrices and using `max_abs_diff` with a tolerance of `EPS = 1e-6` (`PASS`/`FAIL`), which is much more practical than printing and comparing large matrices element by element. It also helped me design `Testcase 4: Benchmark` using `QueryPerformanceCounter`, warmup runs, `srand(42)`, and variable repetition counts (`20, 10, 5, 3, 3`) to reduce timing noise. Additionally, Gemini gave a clear explanation of why `bench_cutoff = 64` is kept fixed when surveying the crossover point (instead of setting it to `32`, `128`, or higher) and helped me verify from the benchmark output table that the empirical crossover point lies in the range `256 < n <= 512` (with Strassen overtaking Schoolbook starting at `n = 512` with `1.09x` and reaching `1.32x` at `n = 1024`).

**WEEK 4**

***Prompt***

- Dựa vào báo cáo tổng kết môn OOP này của tôi, hãy rút ngắn các phần thừa lại và điều chỉnh những mục cần thiết phải thể hiện trong bài cáo cáo tổng kết cho project DSA này
- "12 commits đều đứng tên gmail trong khi thư điện tử trong hồ sơ là 25110027@student.hcmute.edu.vn; từ tuần sau em sửa git config để commit bằng thư điện tử sinh viên". Đây là lời nhận xét của thầy tuần qua, git config là sao, bạn hãy giúp tôi thay đổi lại đúng theo yêu cầu giáo viên nhé.
- Hãy sinh ra giúp tôi 10 câu hỏi chuẩn bị vấn đáp để tôi tự trả lời

***AI tạo ra***

Gemini has reviewed and summarized the OOP project, streamlining the content into seven key sections: Project Overview, Complexity Analysis, Project Structure, Test Cases and Results, How to Build and Run, Limitations, and Conclusion. Additionally, Gemini assisted in updating the Git configuration to ensure commits are associated with the student email address by using the command: git config --local user.email "25110027@student.hcmute.edu.vn". It also provided steps to verify the configuration—checking the email address with: git config user.email and reviewing the most recent commit author using: git log -1. Finally, could you please create a set of 10 questions for me to answer during the oral defense/Q&A portion

***SV check lại***

I am fully satisfied with the assistance AI provided me this week; I encountered no difficulties or issues whatsoever. I have completed my final project report based on the seven key sections suggested by the AI, answered the set of ten questions it generated, and verified that the commit author—following the git config adjustments—is now correctly identified using my student email address rather than my personal one.

# 2. 10 defense Q&A

1. How does Strassen's algorithm reduce the time complexity from O(n ^ 3) to O(n ^ 2.807)?

Answer: Standard divide-and-conquer matrix multiplication requires 8 recursive multiplications of (n/2) * (n/2) sub-matrices, giving T(n) = 8 * T(n/2) + O(n ^ 2) => O(n ^ 3). Strassen cleverly rearranges additions and subtractions to reduce this to 7 recursive products (M1 through M7) and 18 matrix additions/subtractions. By Case 1 of the Master Theorem, T(n) = 7 * T(n/2) + O(n ^ 2) yields O(n ^ (log_2(7))) approximately O(n ^ 2.807)

2. Why is Strassen's algorithm still faster for large $n$ even though it performs more additions and subtractions (18)?

Answer: Adding or subtracting two sub-matrices takes only O(n ^ 2) time, whereas the recursive multiplications dominate the asymptotic growth rate. Once $n$ is large enough, eliminating one recursive multiplication branch per level (from 8 down to 7) saves far more computation than the extra O(n ^ 2) additions/subtractions add.

3. How does the space complexity compare between the two algorithms?

Answer: Schoolbook requires only O(n^2) space to store the input and output matrices with no temporary buffers. Strassen is also asymptotically O(n^2) across recursive levels (the sub-matrix sizes shrink geometrically), but its practical constant factor is much larger due to dynamically allocated temporary matrices at each recursion level and extra storage from zero-padding.

4. Why did you store matrices as a contiguous 1D row-major array instead of a 2D pointer array?

Answer: A contiguous 1D array keeps elements adjacent in memory, which improves cache locality, reduces the number of malloc/free calls, avoids memory fragmentation, and simplifies passing sub-matrices using the index formula i * stride + j.

5. Why is the stride parameter needed when accessing i * stride + j?

Answer: During divide-and-conquer recursion, a sub-matrix is smaller than the full matrix buffer it resides in. The stride stores the actual number of columns in the parent row, ensuring elements are indexed accurately without shifting rows out of alignment.

6. How does your implementation handle matrices whose dimensions are not powers of two?

Answer: In the public wrapper Strassen_Multiply (Module 3), the program uses utilities from Module 1: next_power_of_two finds the smallest power of two >= n, pad_matrix expands the matrices with zero-padding, Strassen_recursive performs the multiplication, and unpad_matrix trims the result back to the original n * n size.

7. What roles does Schoolbook_Multiply (Module 2) play in this project?

Answer: It serves two main roles: Firstly, as a reliable baseline oracle to verify the correctness of Strassen_Multiply across test cases, and as the base case solver when recursive sub-matrices become small enough to stop dividing.

8. In Testcase 3 (large-scale input), why do you compare results using a tolerance EPS = 1e-6 instead of exact equality?

Answer: Floating-point (double) arithmetic introduces minor rounding errors. Because Strassen performs many intermediate additions and subtractions in a different order than Schoolbook, tiny numerical differences can accumulate. Checking within EPS = 1e-6 properly validates numerical correctness.

9. What is your measured crossover point, and why is Strassen slower than Schoolbook for small n?

Answer: The empirical crossover point lies in the range 256 < n <= 512. For n < 256>, Strassen is slower due to runtime overhead: recursive function calls, dynamic heap allocations/deallocations for intermediate sub-matrices, 18 extra matrix additions/subtractions, and zero-padding overhead.

10. What are the main limitations of the current implementation, and how would you improve it?

Answer: The main limitations are repeated malloc/free overhead inside the recursion, wasted memory from zero-padding (in the worst case, a size just above 2^k is padded up to 2^(k + 1), using nearly 4 times the memory), support for square matrices only, and single-threaded execution. Improvements include using a hybrid cutoff (switching to Schoolbook below the crossover size), reusing pre-allocated workspace buffers, and adding multithreading.

# 3. Main commits

- Commit 8433d08: commit vào lúc 23:21, Dec 25th, 2026
- Commit f4edbb8: commit vào lúc 00:32, Dec 31st, 2026
- Commit 543cb20: commit vào lúc 12:53, Dec 31st, 2026
