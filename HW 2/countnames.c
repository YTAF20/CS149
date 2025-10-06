#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAMES 100
#define MAX_NAME_LENGTH 31  // 30 characters + null terminator

// Structure to store name and its count
typedef struct {
    char name[MAX_NAME_LENGTH];
    int count;
} NameCount;

// Function prototypes
void removeNewline(char* str);
int findNameIndex(NameCount* names, int numNames, const char* name);
void printResults(NameCount* names, int numNames);
void processName(NameCount* names, int* numNames, const char* name);

int main(int argc, char* argv[]) {
    NameCount names[MAX_NAMES];
    int numNames = 0;
    int lineNumber = 0;
    char buffer[MAX_NAME_LENGTH];
    FILE* file = NULL;
    
    // Initialize the names array
    for (int i = 0; i < MAX_NAMES; i++) {
        names[i].name[0] = '\0';
        names[i].count = 0;
    }
    
    // Handle command line arguments
    if (argc == 2) {
        // File input mode
        file = fopen(argv[1], "r");
        if (file == NULL) {
            fprintf(stderr, "error: cannot open file\n");
            exit(1);
        }
    } else if (argc == 1) {
        // Standard input mode
        file = stdin;
    } else {
        fprintf(stderr, "Usage: %s [filename]\n", argv[0]);
        exit(1);
    }
    
    // Read lines from file or stdin
    printf("DEBUG: Starting to read file...\n");
    while (fgets(buffer, sizeof(buffer), file) != NULL) {
        printf("DEBUG: Read line %d: '%s'\n", lineNumber + 1, buffer);
        lineNumber++;
        
        // Step 1: Clean up the line (remove newline)
        removeNewline(buffer);
        
        // Step 2: Check if line is empty
        if (strlen(buffer) < 1) {
            fprintf(stderr, "Warning - Line %d is empty.\n", lineNumber);
            continue;  // Skip to next line
        }
        
        // Step 3: Process the name (whitespace-only lines are valid names)
        printf("DEBUG: Processing name: '%s'\n", buffer);
        processName(names, &numNames, buffer);
    }
    printf("DEBUG: Finished reading file. Total lines: %d\n", lineNumber);
    
    // Close file if it was opened from command line
    if (argc == 2) {
        fclose(file);
    }
    
    // Print results
    printf("DEBUG: About to print results. numNames = %d\n", numNames);
    printResults(names, numNames);
    printf("DEBUG: Finished printing results.\n");
    
    return 0;
}

// Remove newline character from string
void removeNewline(char* str) {
    int len = strlen(str);
    if (len > 0 && str[len - 1] == '\n') {
        str[len - 1] = '\0';
    }
}

// Find the index of a name in the names array
// Returns -1 if not found
int findNameIndex(NameCount* names, int numNames, const char* name) {
    for (int i = 0; i < numNames; i++) {
        if (strcmp(names[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}


// Process a single name - add it to the list or increment count
void processName(NameCount* names, int* numNames, const char* name) {
    printf("DEBUG: processName called with '%s', current numNames = %d\n", name, *numNames);
    
    // Step 1: Look for existing name
    int nameIndex = findNameIndex(names, *numNames, name);
    printf("DEBUG: findNameIndex returned %d\n", nameIndex);
    
    if (nameIndex != -1) {
        // Name already exists - just increment count
        names[nameIndex].count++;
        printf("DEBUG: Incremented count for existing name '%s' to %d\n", name, names[nameIndex].count);
    } else if (*numNames < MAX_NAMES) {
        // Name is new and we have space - add it
        strcpy(names[*numNames].name, name);
        names[*numNames].count = 1;
        (*numNames)++;
        printf("DEBUG: Added new name '%s', numNames now = %d\n", name, *numNames);
    } else {
        printf("DEBUG: Array full, ignoring new name '%s'\n", name);
    }
    // If array is full and name is new, we ignore it (as per requirements)
}

// Print the results in the format "name: count"
void printResults(NameCount* names, int numNames) {
    printf("DEBUG: printResults called with numNames = %d\n", numNames);
    for (int i = 0; i < numNames; i++) {
        printf("DEBUG: names[%d] = '%s' (count: %d)\n", i, names[i].name, names[i].count);
        if (names[i].count > 0) {
            printf("%s: %d\n", names[i].name, names[i].count);
        }
    }
    printf("DEBUG: printResults finished\n");
}
