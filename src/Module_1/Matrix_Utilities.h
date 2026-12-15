 //Module 1 
#ifndef Matrix_Utilities_h
#define Matrix_Utilities_h
//Memory management
double* allocate_matrix(int n);
void free_matrix(double *mat);

//Zero-padding to 2^k size
int next_power_of_two(int n);
double* pad_matrix(const double* before, int n, int padded_n);
double* unpad_matrix(const double* after, int padded_n, int n);

//Addition and subtraction two matrices
void add_matrix(const double* A, int sizeA, const double* B, int sizeB, double* C, int sizeC, int n);
void sub_matrix(const double* A, int sizeA, const double* B, int sizeB, double* C, int sizeC, int n);
#endif
