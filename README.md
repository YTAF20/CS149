# Matrix Multiplication Program

## Authors
- Name: [Your Name]
- Email: [Your Email]

## Date Last Modified
[Current Date]

## Purpose
This program performs matrix multiplication and addition as specified in CS149 Assignment 1. It computes R = A * W + B where:
- A is a 1×3 input matrix
- W is a 3×5 weights matrix  
- B is a 1×5 bias matrix
- R is the resulting 1×5 matrix

## How to Compile
```bash
gcc -o matrixmult matrixmult.c -Wall -Werror
```

## How to Run Test Cases

### Test Case 1: Basic Example
```bash
./matrixmult A1.txt W1.txt B1.txt
```
**Expected Output:**
```
Result of A1.txt*W1.txt+B1.txt - [ 46 52 58 64 70 ]
```

### Test Case 2: Files in test/ subdirectory
```bash
./matrixmult test/A1.txt test/W1.txt test/B1.txt
```
**Expected Output:**
```
Result of test/A1.txt*test/W1.txt+test/B1.txt - [ 46 52 58 64 70 ]
```
*Note: You must specify the full path to files in the test/ subdirectory*

### Test Case 3: Error Handling - No Arguments
```bash
./matrixmult
```
**Expected Output:**
```
error: expecting exactly 3 files as input
Terminating, exit code 1.
```

### Test Case 4: Error Handling - Missing Files
```bash
./matrixmult nonexistent.txt missing.txt notfound.txt
```
**Expected Output:**
```
error: cannot open file nonexistent.txt
Terminating, exit code 1.
```

## File Format
- Each line in input files represents a matrix row
- Numbers within a row are space-separated
- Rows are separated by newlines
- Files contain only valid non-negative integers
- No empty lines between non-empty lines

## Program Features
- Handles insufficient data by filling with zeros
- Ignores excess data beyond required dimensions
- Simple file reading with basic error handling
- Proper error handling with appropriate exit codes
- Follows CS149 coding standards and documentation requirements
