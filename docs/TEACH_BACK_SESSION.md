## WEEK 1

This week, I presented and explained—based on my own understanding—the standard method for matrix multiplication as well as the Strassen algorithm, develop a coding plan with four main module for the coming week, as well as test case plans (as detailed in the file WEEKLY_REPORT_1.md). I also performed a manual trace of a small example involving the multiplication of two 4x4 matrices using both methods (as shown in the file Small_Hand_Trace.png).

To verify how Strassen's algorithm works before coding, I hand-traced a small 4 x 4 integer matrix multiplication (A x B). Instead of doing 64 individual element multiplications like the standard method, I split both matrices into four 2 x 2 blocks (A11 to A22 and B11 to B22). From there, I computed the 7 intermediate 2 x 2 products (M1 through M7) using block additions and subtractions, and combined them to form C11, C12, C21, and C22. Comparing the final 4 x 4 matrix from Strassen's steps against my standard row-by-column calculation confirmed that both methods produce the exact same result, even though Strassen saves one recursive multiplication block.

In WEEKLY_REPORT_1.md, you mentioned using a 1D Array(data [i * n + j] instead of 2D Array (data[i][j]) because storing the matrix in a single contiguous 1D array keeps all elements next to each other in RAM. This improves CPU cache locality during row-column access and avoids the overhead of allocating and freeing many separate row pointers at every recursive step.

Syllabus topics needed:

+Recursive and Divide & Conquer: Breaking an n x n matrix into (n/2) x (n/2) quadrants, solving 7 recursive sub-problems, and combining their results.

+Arrays and Memory Organization: Mapping 2D (row, col) matrix indices into a 1D array and understanding how contiguous memory access affects practical execution speed (the empirical crossover point).

+Matrix multiplication

**Prompt**

-Hãy giải thích giúp tôi một cách dễ hiểu về thuật toán Strassen (về cách hoạt động cũng như độ phức tạp của nó)

-Gợi ý giúp tôi xây dựng map plan cũng như các plan test cases dựa vào rubric

-Tại sao nên sử dụng mảng 1 chiều chứ không phải mảng 2 chiều cho ma trận như thông thường

**AI tạo ra**

Gemini provided an easy-to-understand explanation of the Strassen algorithm, covering how it works and its computational complexity. Furthermore, it helped me develop a roadmap and a coding plan, and even suggested a comprehensive, detailed, and accurate set of test cases to implement.

**SV check lại**

I am in agreement with and quite satisfied with the suggestions Gemini provided this week. It offered a very clear explanation of the Strassen algorithm and its computational complexity—approximately O(n^2.807)—while also providing a detailed roadmap and test cases for the coming weeks. Furthermore, it outlined a plan for developing the program, structured into four main components: Matrix Utilities, Schoolbook Multiply, Strassen Multiply, and Benchmark & ​​Test Harness.

Phần lớn những nội dung em viết bằng tiếng Việt sau đó nhờ Google Translate chuyển sang tiếng Anh giúp. Về việc tại sao một số commit không có verified badge là vì em đã sử dụng lệnh git push origin main trong terminal của Visual Studio Code thay vì edit this file và commit trực tiếp ngay trên github, có lẽ điều này đã làm mất cái badge này.

Tuần sau, em sẽ bắt đầu viết chương trình dựa trên plan đã thể hiện trong tuần này.


## WEEK 2

This week, I established the program's foundation, consisting of four main modules. I also executed "Testcase 1," comparing the program's output (Testcase_1_Output.png) against the results from the small hand-trace example prepared last week (Small_Hand_Trace.png). Detailed explanations of the code within each module can be found in WEEKLY_REPORT_2.md.

Specifically, regarding Module 1, I introduced a function not mentioned in last week's report: `int next_power_of_two(int n)`. This function is used when dealing with a square matrix whose dimension, k, is not a power of two (i.e., it does not satisfy 2^n = k for some natural number n). It allows the program to determine the nearest valid dimension required to perform the `pad_matrix` operation.

**Prompt**
- Dựa vào WEEKLY_REPORT_1.md này, hãy giúp tôi xây dựng Module 1: Matrix_Utilities
- Giải thích giúp tôi mục đích của việc sử dụng hàm int next_power_of_two
- Hãy giúp tôi xây dựng Module 3: Strassen_Multiply
- Thuật toán Strassen có một chút sai sót, bạn hãy kiểm tra bản sửa lại của tôi xem đã đúng chưa?

**SV check lại**
Aside from a few issues regarding libraries and a slight error in the formula for the Strassen algorithm, I am very satisfied with the assistance the AI ​​provided me this week. It helped with writing code—specifically by clearly and accurately defining the edge cases for program termination—and provided an exceptionally clear and detailed explanation of the purpose of `next_power_of_two`. This was instrumental in helping me verify my program after I made some corrections to the Strassen algorithm.


## WEEK 3

This week, I have done:
- Complete all four test cases (Update Testcase 1: provide fixed input data as hand-trace and build Testcase 2, 3 and 4).
- Determine the actual crossover point.
A more detailed explanation regarding the purpose and construction process for each test case has been provided in "WEEKLY_REPORT_3.md".

### Benchmark Measurements (bench_cutoff = 64)

| Size (n) | Runs | Schoolbook (s) | Strassen (s) | Speedup | Faster |
| :---: | :---: | :---: | :---: | :---: | :--- |
| 64 | 20 | 0.000113 | 0.000149 | 0.75x | Schoolbook |
| 128 | 10 | 0.000771 | 0.001019 | 0.76x | Schoolbook |
| 256 | 5 | 0.005943 | 0.005994 | 0.99x | Schoolbook |
| 512 | 3 | 0.048576 | 0.044484 | 1.09x | Strassen |
| 1024 | 3 | 0.493340 | 0.374602 | 1.32x | Strassen |

From these measurements, the empirical crossover point for my implementation (bench_cutoff = 64) lies in the range 256 < n <= 512: Schoolbook_Multiply is faster at n = 64 and 128, nearly tied at n = 256 (0.99x), and Strassen_Multiply clearly pulls ahead starting at n = 512 (1.09x) and n = 1024 (1.32x).

### Explanation of Surprises

What surprised me most this week happened when I changed cutoff from 64 to 512: after seeing Strassen win starting at n = 512, I tried setting cutoff = 512, and the results changed immediately—at n = 512 Strassen no longer stood out clearly, at n = 256 it occasionally looked slightly faster, and only at n = 1024 did it win clearly. Through checking if (n <= cutoff) in Strassen_Multiply.c, I understood why: raising cutoff = 512 makes every input with n <= 512 fall straight back to Schoolbook_Multiply (so n = 512 runs the same algorithm as the baseline, and occasional tiny wins at n = 256 are just OS/CPU timing noise). That taught me to separate the two questions: fix cutoff = 64 while varying n to find the crossover point, rather than changing cutoff and expecting the same crossover table.

**Prompt**

- Hãy giúp tôi random ma trận để thực hiện Testcase 3, đồng thời có cách nào để in ra output một cách hợp lý vi ma trận có kích thước lớn để in ra và so sánh thì khá khó khăn.
- Hãy giúp tôi tiến hành thực hiện Testcase 4: Benchmark.
- Tại sao không để cutoff = 128 hay 32, Strassen bắt đầu nhanh hơn Schoolbook khi n > 256 tại sao không để cutoff bằng khoảng đó?
- Theo ảnh output này, kiểm tra xem crossover point sẽ nằm trong khoảng 256 -> 512 đúng chứ

**AI tạo ra**

Gemini has been a great help to me this week in continuing to run test cases for the program; it provided thorough explanations for why specific cutoff values ​​were chosen, while also assisting with program testing and the determination of the crossover point.

**SV check lại**
I am in agreement with and quite satisfied with the suggestions Gemini provided this week. It helped me build `Testcase 3` by generating random floating-point matrices and using `max_abs_diff` with a tolerance of `EPS = 1e-6` (`PASS`/`FAIL`), which is much more practical than printing and comparing large matrices element by element. It also helped me design `Testcase 4: Benchmark` using `QueryPerformanceCounter`, warmup runs, `srand(42)`, and variable repetition counts (`20, 10, 5, 3, 3`) to reduce timing noise. Additionally, Gemini gave a clear explanation of why `bench_cutoff = 64` is kept fixed when surveying the crossover point (instead of setting it to `32`, `128`, or higher) and helped me verify from the benchmark output table that the empirical crossover point lies in the range `256 < n <= 512` (with Strassen overtaking Schoolbook starting at `n = 512` with `1.09x` and reaching `1.32x` at `n = 1024`).

## WEEK 4

This week, I have done:
- Finalize the full project report (complete complexity analysis, limitations, and final benchmark summary).
- Complete the 4-week AI Usage Log and personal reflection.
- Prepare 10 defense Q&As and practice live code-modification walkthroughs.
A more detailed explanation regarding the purpose and construction process for each test case has been provided in "WEEKLY_REPORT_4.md".

**Prompt**

- Dựa vào báo cáo tổng kết môn OOP này của tôi, hãy rút ngắn các phần thừa lại và điều chỉnh những mục cần thiết phải thể hiện trong bài cáo cáo tổng kết cho project DSA này
- "12 commits đều đứng tên gmail trong khi thư điện tử trong hồ sơ là 25110027@student.hcmute.edu.vn; từ tuần sau em sửa git config để commit bằng thư điện tử sinh viên". Đây là lời nhận xét của thầy tuần qua, git config là sao, bạn hãy giúp tôi thay đổi lại đúng theo yêu cầu giáo viên nhé.
- Hãy sinh ra giúp tôi 10 câu hỏi chuẩn bị vấn đáp để tôi tự trả lời

**AI tạo ra**

Gemini has reviewed and summarized the OOP project, streamlining the content into seven key sections: Project Overview, Complexity Analysis, Project Structure, Test Cases and Results, How to Build and Run, Limitations, and Conclusion. Additionally, Gemini assisted in updating the Git configuration to ensure commits are associated with the student email address by using the command: git config --local user.email "25110027@student.hcmute.edu.vn". It also provided steps to verify the configuration—checking the email address with: git config user.email and reviewing the most recent commit author using: git log -1. Finally, could you please create a set of 10 questions for me to answer during the oral defense/Q&A portion

**SV check lại**

I am fully satisfied with the assistance AI provided me this week; I encountered no difficulties or issues whatsoever. I have completed my final project report based on the seven key sections suggested by the AI, answered the set of ten questions it generated, and verified that the commit author—following the git config adjustments—is now correctly identified using my student email address rather than my personal one.

### Reflections

Since this is my individual project for the Data Structures and Algorithms course, I encountered several initial challenges—understanding how to translate Strassen's mathematical formulas into working C code, deciding how to organize the program into clean modules, and choosing an efficient memory representation instead of relying on traditional 2D pointer arrays. To build a solid foundation, I broke the project down into four modules (Matrix_Utilities, Schoolbook_Multiply, Strassen_Multiply, and main.c) and improved the implementation incrementally each week. I also paid close attention to my weekly reports and teach-back materials to ensure they followed the course rubric carefully. Although getting used to the proper workflow—documenting test cases, organizing assets, managing commits on GitHub, and properly declaring AI usage—took some adjustment at first, the process became much smoother and more professional by the final week.

Throughout the project, AI served as a helpful companion. It supported me from the early stages—helping me clarify concepts like the Master Theorem, design test cases, structure documentation, and debug tricky issues. However, I made sure to review and verify every suggestion carefully rather than accepting it blindly. While AI was useful for drafting ideas and outlining documentation, its outputs sometimes missed project-specific details, introduced typos, or produced verbose code that didn't match my actual folder structure or implementation. As a result, I took the initiative to test everything myself, verify edge cases (Identity, Zero, n = 0, n = 1, non-power-of-2, and all-duplicate matrices), and refine both the code and the final report so they stayed accurate, readable, and consistent with my actual results.

Upon completing the Polynomial and Matrix Arithmetic: Strassen's Algorithm project, I gained many valuable insights—most notably, a practical understanding of how theoretical complexity compares to real-world performance. Seeing the empirical crossover point fall in the range 256 < n <= 512 helped me realize that a better Big-O complexity O(n^ 2.807) vs. O(n ^ 3) does not automatically mean faster execution for every input size; recursion overhead, dynamic memory allocations, padding, and cache locality matter just as much. I also became much more comfortable working with C memory management, modular design, and GitHub version control.

Overall, this project was a worthwhile learning experience. The challenges, debugging sessions, and iterative revisions strengthened my critical thinking and problem-solving skills, while using AI responsibly taught me how to treat it as an assistant rather than a substitute for understanding. I am confident that the knowledge and habits I built through this project will serve as a strong foundation for my future coursework and development.