/*
 * Description: Matrix multiplication program that performs R = A * W + B
 *              where A is 1x3, W is 3x5, B is 1x5, and R is 1x5
 * Author: [Your Name]
 * Author Email: [Your Email]
 * Last Modified: [Current Date]
 * Creation Date: [Current Date]
 */

// Include necessary libraries for file operations and program control
#include <stdio.h>   // For file operations (fopen, fclose, fscanf, printf)
#include <stdlib.h>  // For exit() function

// Matrix dimensions as specified in assignment - these are constants that define the fixed sizes
#define A_ROWS 1    // Matrix A has 1 row
#define A_COLS 3    // Matrix A has 3 columns
#define W_ROWS 3    // Matrix W has 3 rows
#define W_COLS 5    // Matrix W has 5 columns
#define B_ROWS 1    // Matrix B has 1 row
#define B_COLS 5    // Matrix B has 5 columns

/*
 * Function: print_error_and_exit
 * Purpose: Prints error message to stderr and exits with code 1
 * Assumptions: message is a valid null-terminated string
 * Input: message - error message to print
 * Return: None (exits program)
 */
void print_error_and_exit(const char* message) {
    fprintf(stderr, "%s\n", message);                    // Print the error message to stderr (error output)
    fprintf(stderr, "Terminating, exit code 1.\n");     // Print termination message to stderr
    exit(1);                                            // Exit the program with error code 1
}

/*
 * Function: read_matrix_from_file
 * Purpose: Reads matrix data from file, handling insufficient/excess data
 * Assumptions: filename is valid, matrix is pre-allocated, file contains integers
 * Input: filename - name of file to read, matrix - array to store data, rows/cols - dimensions
 * Return: None (fills matrix array)
 */
void read_matrix_from_file(const char* filename, int* matrix, int rows, int cols) {
    // Open the file for reading
    FILE* file = fopen(filename, "r");                                       // Try to open the file
    if (file == NULL) {                                                      // If file not found
        fprintf(stderr, "error: cannot open file %s\n", filename);           // Print error message
        return;                                                              // Exit function
    }
    
    // Read each row of the matrix
    for (int row = 0; row < rows; row++) {                                   // Loop through each row
        // Read each column in the current row
        for (int col = 0; col < cols; col++) {                              // Loop through each column
            // Try to read a number from the file
            if (fscanf(file, "%d", &matrix[row * cols + col]) != 1) {       // Try to read one integer
                matrix[row * cols + col] = 0;                               // If no number found, put 0
            }
        }
    }
    
    fclose(file);                                                            // Close the file
}

/*
 * Function: matrix_multiply
 * Purpose: Performs matrix multiplication A * W where A is 1x3 and W is 3x5
 * Assumptions: A, W, and result are valid arrays with correct dimensions
 * Input: A - 1x3 matrix, W - 3x5 matrix, result - output array for 1x5 result
 * Return: None (fills result array)
 */
void matrix_multiply(int* A, int* W, int* result) {
    // This for loop iterates through each row of matrix A
    for (int i = 0; i < A_ROWS; i++) {                                       // Loop through each row of A (0 to A_ROWS-1)
        // This for loop iterates through each column of matrix W
        for (int j = 0; j < W_COLS; j++) {                                   // Loop through each column of W (0 to W_COLS-1)
            result[i * W_COLS + j] = 0;                                      // Initialize result element to 0
            // This for loop computes the dot product of row i of A and column j of W
            for (int k = 0; k < A_COLS; k++) {                               // Loop through each element in the dot product
                result[i * W_COLS + j] += A[i * A_COLS + k] * W[k * W_COLS + j];  // Add A[i][k] * W[k][j] to result[i][j]
            }
        }
    }
}

/*
 * Function: matrix_add
 * Purpose: Performs matrix addition A + B where both are 1x5 matrices
 * Assumptions: A, B, and result are valid arrays with correct dimensions
 * Input: A - first 1x5 matrix, B - second 1x5 matrix, result - output array
 * Return: None (fills result array)
 */
void matrix_add(int* A, int* B, int* result) {
    // This for loop iterates through each row of the matrices
    for (int i = 0; i < A_ROWS; i++) {                                       // Loop through each row (0 to A_ROWS-1)
        // This for loop iterates through each column of the matrices
        for (int j = 0; j < W_COLS; j++) {                                   // Loop through each column (0 to W_COLS-1)
            result[i * W_COLS + j] = A[i * W_COLS + j] + B[i * W_COLS + j];  // Add corresponding elements: result[i][j] = A[i][j] + B[i][j]
        }
    }
}

int main(int argc, char* argv[]) {
    // Check for correct number of arguments (program name + 3 files)
    if (argc != 4) {                                                         // If not exactly 4 arguments (program name + 3 files)
        print_error_and_exit("error: expecting exactly 3 files as input");   // Print error and exit with code 1
    }
    
    // Initialize matrices with zeros as required by assignment
    int A[A_ROWS * A_COLS] = {0};                                            // Create array for matrix A (1x3), initialize to 0
    int W[W_ROWS * W_COLS] = {0};                                            // Create array for matrix W (3x5), initialize to 0
    int B[B_ROWS * B_COLS] = {0};                                            // Create array for matrix B (1x5), initialize to 0
    int temp[A_ROWS * W_COLS] = {0};                                         // Create array for temporary result (1x5), initialize to 0
    int result[A_ROWS * W_COLS] = {0};                                       // Create array for final result (1x5), initialize to 0
    
    // Read matrices from files (error checking is done inside the function)
    read_matrix_from_file(argv[1], A, A_ROWS, A_COLS);                       // Read matrix A from first file argument
    read_matrix_from_file(argv[2], W, W_ROWS, W_COLS);                       // Read matrix W from second file argument
    read_matrix_from_file(argv[3], B, B_ROWS, B_COLS);                       // Read matrix B from third file argument
    
    // Perform matrix multiplication A * W
    matrix_multiply(A, W, temp);                                             // Calculate A * W and store in temp array
    
    // Perform matrix addition (A*W) + B
    matrix_add(temp, B, result);                                             // Calculate (A*W) + B and store in result array
    
    // Print result
    printf("Result of %s*%s+%s - [", argv[1], argv[2], argv[3]);             // Print the beginning of the result message
    for (int j = 0; j < W_COLS; j++) {                                       // Loop through each element in the result
        printf(" %d", result[j]);                                            // Print each number in the result array
    }
    printf(" ]\n");                                                          // Print closing bracket and newline
    
    return 0;                                                                // Exit with success code 0
}
