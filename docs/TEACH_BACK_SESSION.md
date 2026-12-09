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
