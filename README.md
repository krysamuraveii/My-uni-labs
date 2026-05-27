informatics – First Semester C Programming
Fundamental C programming tasks focusing on integer processing, series expansion, arrays, strings, and dynamic memory.

Integer Processing
A program that processes one or more integers according to a variant task. It includes at least two functions, performs input validation, and uses no global variables.

Function Series Expansion
Two programs: one computes a function using a specified number of series terms; the other uses a given precision. Both compare the series result with the standard library function. The tasks also involve evaluating convergence and approximation error.

Array Operations
Given two integer arrays representing numerators and denominators of fractions, the program finds the smallest and largest fraction by absolute value (without using division). It then creates a new array of fractions whose values lie between them and removes those elements from the original arrays.

String Processing
For each word in a string, the program replaces sequences of repeated identical characters with a single occurrence of that character.

Sorting Algorithms
Implements Shaker sort and Insertion sort on an array of Voter structures (name, polling station number, age). Supports console and file I/O (both text and binary formats), sorting by any field with reverse order, and timing comparisons against the standard qsort() function. Command-line options are handled with getopt.

Linked Lists
Splits words in a string into chunks of at most N characters using a singly linked list. Each character is stored as a node, and spaces are inserted as needed.

aisd2025 – Algorithms and Data Structures (C)
Advanced data structures and algorithms implemented in C, including non‑rectangular matrices, stacks/deques, hash tables, binary search trees, and graphs.

Non‑rectangular Matrices
Working with jagged arrays (rows of different lengths). An additional task stores the matrix in a binary file with random access – only the current element resides in memory; matrix metadata is read from a file header.

Stack / Deque / Queue Library
A library implementing a linear data structure (stack, deque, or queue) in two ways: a dynamic array (vector) with fixed initial capacity (overflow handled) and a singly linked list (no overflow). The two implementations share a common interface via opaque pointers or conditional compilation. The project is built with Make/CMake and supports both static and dynamic libraries.

Hash Table (Key–Space)
A table storing key‑value pairs. Supports insert (unique key), delete by key, search (returns copies of all found entries), print, and import from a text file. An optional iterator interface is provided (create, next, prev, compare, access).

Auto‑resizing Hash Table
Same as above, but with automatic expansion when the load factor reaches 1. The new size is a prime number.

Binary Search Tree (BST)
A BST with non‑recursive operations: insert, delete, traversal, search by key, and a special search (depending on variant). Features formatted tree output, Graphviz visualization, loading from a text file, timing, and complexity analysis.

BST for Fast Word/Number Search
Builds a BST from a text or binary file (words or numbers) to count frequencies or locate the first occurrence. Returns line numbers or positions depending on the variant (duplicates allowed or not; key/value types vary).

Graph (Adjacency Lists)
Graph implementation using adjacency lists. Operations include traversal (BFS/DFS), shortest path (Dijkstra), add/remove vertex/edge, modify vertex/edge data, output adjacency lists, and graphical rendering via Graphviz. Includes performance testing on large datasets (≥1000 vertices).

oop2025 – Object‑Oriented Programming (C++)
Projects in C++20/23 focusing on classes, inheritance, templates, STL, and multithreading. Each project follows SOLID principles, uses CMake, and includes unit tests (GTest/Catch2) and Doxygen documentation.

URL Encoding (Function Overloads)
Converts a subscriber struct (name, phone number, last call timestamp) to and from application/x-www-form-urlencoded format. Three overloads are implemented for: const char*, const char* + size_t, and std::string.

Classes: Ternary Signal & Timing Diagram
Simple class – a ternary signal (states 0, 1, X) with a duration. Methods: constructors (value+duration, from string), split at a given moment, increase/decrease duration, graph formatting.

Complex class – a sequence of ternary signals (a timing diagram). Methods: constructors (constant level, from string), concatenation (+=), replace interval, duplicate (*), shift (>>, <<).

Class Hierarchy: Package Manager
Models a software package manager. Package types: main (user applications), auxiliary (libraries), and empty (points to the latest version of another package). Operations include: install with dependency resolution, remove with automatic cleanup of unused auxiliary packages, global update, split an auxiliary package into parts, and merge non‑empty packages. The dependency graph is kept acyclic. Additionally, a template container with iterators is implemented (STL containers are not allowed for educational purposes). An optional multithreading extension runs selected operations in parallel and compares performance.

assembler – Assembly Language
Low‑level programming assignments written in assembly. The following three tasks were completed:

String Word Filter
Reads a string from a file. The file path is provided via an environment variable. The program removes words whose last character differs from the last character of the first word in the string, then prints the result to standard output.

Series Expansion: ln(x + √(1+x²))
Computes the value of the function using its series expansion for |x| ≤ 1. The input consists of a value x and a desired precision. The program outputs both the result obtained from the series and the result from the standard library function. Double‑precision floating‑point numbers are used.

Gaussian Blur on PNG Images
Applies a 3×3 Gaussian blur kernel (1/16 × [1 2 1; 2 4 2; 1 2 1]) to a PNG image. Boundary handling is done by generating a temporary enlarged image: edge pixels are copied outward so that every original pixel has the necessary neighbours for convolution.

Common Requirements Across All Labs
Modular design – logically separated functions/files, no global variables.

Input validation – handles incorrect input gracefully and continues or exits with a clear message.

Memory management – no leaks, checked with Valgrind, sanitizers, or IDE tools.

Build system – uses Make or CMake for multi‑file projects.

Documentation – Doxygen for C++ projects; clear comments for C and assembly.

Testing – unit tests (GTest/Catch2) for C++ classes; manual testing via interactive menu for C and assembly labs.

Repository Structure
text
.
├── informatics/          # First‑semester C labs
│   ├── 1/             # Integer processing
│   ├── 2/             # Series expansion
│   ├── 3/             # Arrays & fractions
│   ├── 4/             # String processing
│   ├── 5/             # Sorting algorithms
│   └── 6/             # Linked lists
├── aisd2025/             # Algorithms & data structures (C)
│   ├── 1/   # Jagged matrices + file storage
│   ├── 2/      # Stack/deque/queue library (vector & list)
│   ├── 3/       # Key‑space table (basic + auto‑resize)
│   ├── 4a/              # Binary search tree
│   ├── 4b/       # Fast word/number search using BST
│   └── 5/            # Graph with adjacency lists
├── oop2025/              # Object‑oriented programming (C++)
│   ├── 1/        # Function overloads for URL encoding
│   └── 2/  # Class hierarchy – package manager
└── assembler/            # Assembly language labs
    ├── 3/      # Remove words by last character
    ├── 4/        # ln(x + sqrt(1+x²)) via series expansion
    └── 5/    # Gaussian blur on PNG images
Building and Running
Each subproject contains its own Makefile or CMakeLists.txt. Typical steps:

For C projects with Make:

bash
cd informatics/lab5
make
./program
For C++ projects with CMake:

bash
cd oop2025/package_manager
mkdir build && cd build
cmake ..
make
./package_manager_app
For assembly projects: refer to the individual README or Makefile inside each subdirectory, as assembler build commands depend on the specific toolchain (e.g., nasm, yasm, or gas).

Notes
No variant numbers or university details are disclosed – only the core functionality is described.

Some labs include an interactive menu; others use command‑line arguments or file I/O.

Graphical outputs (Graphviz for trees and graphs, PNG blur result) are saved as files that can be viewed with standard tools.

License
This repository is for educational purposes. Feel free to explore the code as a reference for learning C, data structures, algorithms, assembly, and object‑oriented design.
