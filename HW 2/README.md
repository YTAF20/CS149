# Count Names Program

## Overview
This program counts the frequency of names in a text file or from standard input. Each line in the input is treated as a single name, and the program outputs how many times each unique name appears.

## Compilation
To compile the program, use the following command:
```bash
gcc -o countnames countnames.c -Wall -Werror
```

## Usage

### File Input
Read names from a file:
```bash
./countnames names.txt
```

### Standard Input
Read names from standard input:
```bash
./countnames
# Type names and press Ctrl+D to end input
```

Or pipe input from another command:
```bash
cat names.txt | ./countnames
./countnames < names.txt
```

### Output Redirection
To see only error messages:
```bash
./countnames names.txt > /dev/null
```

To ignore error messages:
```bash
./countnames names.txt 2> /dev/null
```

## Features

### Input Handling
- **File Input**: Reads from a file specified as a command-line argument
- **Standard Input**: Reads from stdin when no filename is provided
- **Multiple Files**: Can process multiple files when piped together (e.g., `cat file1.txt file2.txt | ./countnames`)

### Line Processing
- **Empty Lines**: Empty lines are ignored and a warning is printed to stderr
- **Whitespace-Only Lines**: Lines containing only whitespace are treated as valid names
- **Name Length**: Supports names up to 30 characters long
- **Character Set**: Handles ASCII characters (0-127)

### Output Format
The program outputs each unique name followed by its count:
```
Name1: 5
Name2: 3
Name3: 1
```

### Error Handling
- **File Not Found**: Prints "error: cannot open file" to stderr and exits with code 1
- **Empty Lines**: Prints warning messages to stderr for each empty line encountered
- **Memory Limits**: Supports up to 100 distinct names (as per assignment requirements)

## Data Structure
The program uses an array of structures to store name-count pairs:
```c
typedef struct {
    char name[MAX_NAME_LENGTH];
    int count;
} NameCount;
```

## Testing
To test the program with the provided test cases:
```bash
# Compile the program
gcc -o countnames countnames.c -Wall -Werror

# Test with a sample file
./countnames names.txt

# Test with sorted output
./countnames names.txt | sort

# Test with error messages hidden
./countnames names.txt 2> /dev/null | sort
```

## Runtime Performance
The program uses a simple array-based approach for storing names, which provides O(n) lookup time for each name. While not as efficient as a hash table, this approach meets the assignment requirements and can handle unlimited input lines (though only 100 distinct names can be stored).

## Exit Codes
- **0**: Success (normal execution)
- **1**: Error (file cannot be opened)

## Requirements Met
- ✅ Compiles cleanly with `gcc -Wall -Werror`
- ✅ Handles both file input and standard input
- ✅ Processes empty lines with appropriate warnings
- ✅ Treats whitespace-only lines as valid names
- ✅ Supports up to 100 distinct names
- ✅ Handles names up to 30 characters long
- ✅ Uses proper C string handling with null termination
- ✅ Implements proper error handling and exit codes
- ✅ Outputs results in the required format
