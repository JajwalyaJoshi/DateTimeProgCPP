# DateTimeProgCPP
Custom C++ hash set implementation for datetime validation and duplicate removal without STL containers.


Date-Time Validation and Duplicate Removal Utility



Overview:

This project processes a text file containing date-time strings, validates each entry against supported formats, removes duplicate valid entries, and writes only unique valid values to an output file.

The solution was implemented in C++ without using STL containers such as std::set or std::unordered_set. A custom hash table (StringHashSet) using separate chaining with linked lists is implemented to efficiently detect duplicates.



Project Structure:
Workspace
│
└── Project
    │
    ├── README.txt
    │    
    │
    ├── projFiles
    │   ├── HashSet.h
    │   ├── HashSet.cpp
    │   ├── Validator.h
    │   └── Validator.cpp
    │
    ├── src
    │   └── main.cpp
    │
    └── test
        ├── sample_input.txt
        └── output.txt

Note: If src/main.cpp is not detected by CodeLite, try moving it to Project/main.cpp (root level).





Components:
main.cpp

Responsible for:

Reading command-line arguments.
Opening input and output files.
Reading the input file line by line.
Performing minor string cleanup (removing carriage return characters).
Calling the validator for format validation.
Calling the custom hash set to detect duplicates.
Writing unique valid entries to the output file.
Displaying processing statistics.





Validator

Files:

Validator.h
Validator.cpp


Responsible for validating date-time strings.

Supported formats:

YYYY-MM-DDThh:mm:ssZ
YYYY-MM-DDThh:mm:ss+hh:mm
YYYY-MM-DDThh:mm:ss-hh:mm


Validation includes:

Length check
Separator check
Numeric digit validation
Range validation for:
Month
Day
Hour
Minute
Second
Timezone offset





HashSet

Files:

HashSet.h
HashSet.cpp


A custom hash table implementation used to store unique values.

Features:

Custom FNV-1a hash function
Collision handling using separate chaining
Dynamic rehashing
Duplicate detection
Average O(1) insertion and lookup

Each bucket contains a linked list of nodes:

Bucket
  |
  v
Node -> Node -> Node -> nullptr






Processing Flow
Input File
    |
    v
Read Line
    |
    v
Remove '\r'
    |
    v
Validate Date-Time
    |
    +---- Invalid ----> Skip
    |
    v
Insert Into HashSet
    |
    +---- Duplicate ----> Skip
    |
    v
Write To Output File

Running the Application

The application expects two command-line arguments:

<input-file> <output-file>


Example:

DateTimeProgramCpp.exe
sample_input.txt
output.txt


In CodeLite, the arguments can be configured through:

Project Settings
    -> General
        -> Program Arguments


Example arguments:

test/sample_input.txt test/output.txt

Sample Input
2026-08-25T14:30:45Z
2026-08-25T14:30:45Z
2026-08-25T23:59:59-05:30

Sample Output
2026-08-25T14:30:45Z
2026-08-25T23:59:59-05:30


Only the first occurrence of a valid value is written.

Console Output:

After processing completes, statistics are displayed:

Processing completed successfully.

Unique valid values : X
Duplicate values    : Y
Invalid values      : Z




Complexity Analysis
Date-Time Validation
O(L)


Where:

L = length of input string

Hash Lookup / Insert

Average case:

O(1)


Worst case:

O(n)


where all values collide into the same bucket.

Overall Processing

For N input records:

O(N)

average case due to constant-time hash table operations.

Design Decisions
Implemented a custom hash set instead of using STL containers.
Used separate chaining to handle hash collisions.
Rehashing is performed when the load factor reaches 75%.
Validation logic is separated from storage logic for better maintainability.
Error handling is provided for file operations and memory allocation failures.



Future Improvements

Possible enhancements include:

Full calendar validation (e.g., rejecting February 31st).
Support for leap years.
Unit tests for validator and hash table components.
Deletion support in the hash table.
Cleanup logic to be updated



Author: Jajwalya Joshi
 Language: C++
 Development Environment: CodeLite
 Assignment Goal: Validate date-time strings and remove duplicate entries using a custom hash-based data structure without STL containers.
