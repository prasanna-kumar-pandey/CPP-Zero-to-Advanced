![C++ course cover: 119 nested squares](images/cover.png)

# ⚡ C++: Zero to Advanced (Day-wise)

**119 days · 361 source files**

A complete, day-by-day **modern C++ (C++20/23)** course: from your first `std::cout` to OOP, the rule of five and move semantics, templates and concepts, the whole STL, ranges, error handling with exceptions and `std::expected`, files and `std::filesystem`, multithreading, build systems, debugging and testing, performance, data structures and algorithms, and interview preparation. Every day has notes, 2 to 4 complete programs and practice questions.

## 🛠️ Setup (Day 2 explains every step)
1. Install a C++20 compiler:
   - **Linux:** `sudo apt install g++ cmake gdb` (GCC 13 or newer recommended)
   - **Windows:** Visual Studio 2022 (workload "Desktop development with C++"), or MSYS2 → `pacman -S mingw-w64-ucrt-x86_64-gcc`
   - **macOS:** `xcode-select --install` (Clang) or `brew install gcc`
2. Install an editor: **VS Code** with the C/C++ and CMake Tools extensions (or Visual Studio / CLion).
3. Clone this repo: `git clone https://github.com/prasanna-kumar-pandey/CPP-Zero-to-Advanced.git`
4. Start at **[Day 001](Day-001-What-is-C-and-Why-Learn-It/README.md)**.

## ▶️ Running an example
Every `.cpp` file starts with the command to build and run it:
```
g++ -std=c++20 -Wall -Wextra example_1.cpp -o example_1
./example_1            # Windows: example_1.exe
```
With MSVC: `cl /std:c++20 /EHsc /W4 example_1.cpp`. While learning, also add `-g -fsanitize=address,undefined` (GCC/Clang) to catch memory bugs.

Some files contain lines like these (they are normal comments):
- `// Input: 5 7` — sample keyboard input to type when the program asks for it
- `// Compile: g++ main.cpp meter.cpp -o app` — programs made of several files
- `// Run: ./main 12 8 7` — command-line arguments
- `// Std: c++23` — the example needs C++23 (`-std=c++23`, e.g. `std::expected`)
- Day 105 also has a `Makefile` and a `CMakeLists.txt` for a multi-folder project.

### ✅ Tested code
Every program in this repo was compiled with **`g++ -std=c++20 -Wall -Wextra -Wpedantic`** (zero warnings, except one lesson that shows a warning on purpose and says so) and run with its sample input under **AddressSanitizer** and **UndefinedBehaviorSanitizer**, which catch memory errors, leaks and undefined behaviour. The outputs were checked by hand.

## 🎯 Phases

| Phase | What you learn |
|-------|----------------|
| **Introduction** | What C++ is and where it is used, compilers and IDEs, CMake, the first program, namespaces, the build process, tokens and literals |
| **Basics** | Variables and `auto`, types and limits, `const`/`constexpr`/`consteval`, casts, all operators including `<=>`, precedence, `cin`/`getline`, `iomanip` and `std::format`, `<cmath>` and `<random>` |
| **Control Flow** | `if` with initialisers, `switch` and `enum class`, loops and range-for, nested loops, pattern and number programs, games |
| **Functions** | Parameters by value/reference/pointer, default arguments, overloading, `inline`, `static` and `thread_local`, recursion, lambdas, multi-file programs |
| **Arrays & Strings** | C arrays, `std::array`, `std::span`, `std::vector`, matrices, `std::string`, `string_view`, string streams, string problems |
| **Pointers & Memory** | Pointers and `const`, pointer arithmetic, references, function pointers, `new`/`delete`, RAII, `unique_ptr`, `shared_ptr`/`weak_ptr`, memory layout and sanitizers |
| **Object-Oriented Programming** | Classes, constructors and destructors, `this`, `static`, `friend`, operator overloading, rule of 3/5/0, move semantics, inheritance, virtual functions, abstract classes, multiple inheritance, RTTI, `std::variant` |
| **Templates** | Function and class templates, CTAD, specialisation, non-type parameters, variadic templates and fold expressions, perfect forwarding, concepts, type traits, `if constexpr`, CRTP and policies |
| **The STL** | Iterators, every sequence and associative container, custom hashes, adapters, `pair`/`tuple`, structured bindings, the algorithm library, `std::function`, ranges and views |
| **Error Handling** | Exceptions and stack unwinding, custom exception hierarchies, exception safety and `noexcept`, `optional`, `variant`, `any`, `expected`, `error_code` |
| **Files & Streams** | Text and binary files, serialisation, CSV processing, stream manipulators, `std::filesystem` |
| **Modern C++** | `chrono` and calendars, `<random>`, compile-time programming, attributes, `std::format`, `<=>`, designated initialisers, coroutines, modules, C++23 |
| **Concurrency** | `thread`/`jthread`, mutexes and locks, condition variables, atomics and the memory model, futures and `async`, latches, barriers, semaphores, a thread pool |
| **Advanced & Tooling** | The preprocessor, unions and bit-fields, `volatile`, placement new, undefined behaviour, Make and CMake, gdb, `source_location`, unit testing, performance, pImpl, type erasure |
| **DSA in C++** | Linked lists, BSTs, heaps, sorting algorithms, BFS/DFS, topological sort, Dijkstra, union-find, MST, dynamic programming, greedy, two pointers, binary search on the answer |
| **Interview Preparation** | 20 core concept questions with code proofs, output-prediction puzzles, array/string/bit problems, design questions (String class, singleton, rate limiter, parking lot) |

## 👤 Author

**Prasanna Kumar Pandey**, PhD Scholar (Electrical Engineering, Artificial Neural Networks), NIT Kurukshetra · GitHub: [@prasanna-kumar-pandey](https://github.com/prasanna-kumar-pandey) · LinkedIn: [prasanna-kumar-pandey](https://www.linkedin.com/in/prasanna-kumar-pandey)

More from me: [Python](https://github.com/prasanna-kumar-pandey/Python-Zero-to-Advanced) · [Machine Learning](https://github.com/prasanna-kumar-pandey/Machine-Learning-Zero-to-Advanced) · [MATLAB](https://github.com/prasanna-kumar-pandey/MATLAB-Zero-to-Advanced) · [SQL](https://github.com/prasanna-kumar-pandey/SQL-Zero-to-Advanced) · [C](https://github.com/prasanna-kumar-pandey/C-Programming-Zero-to-Advanced) · [Java](https://github.com/prasanna-kumar-pandey/Java-Zero-to-Advanced) · [DSA with Java](https://github.com/prasanna-kumar-pandey/DSA-with-Java) · [AgentML Studio](https://github.com/prasanna-kumar-pandey/AgentML-Studio)

If this course helps you, please ⭐ star the repo and share it!

# 📅 Day-wise Contents

## Introduction (Day 1 – Day 5)

_What C++ is and where it is used, installing a compiler and an editor, your first program, how source code becomes an executable (preprocessing, compiling, linking), and the building blocks of C++ code._

| Day | Topic | Files |
|-----|-------|-------|
| 001 | [What is C++ and Why Learn It](Day-001-What-is-C-and-Why-Learn-It/README.md) | 3 |
| 002 | [Setting Up: Compiler, Editor, Build Commands and CMake](Day-002-Setting-Up-Compiler-Editor-Build-Commands-and-CMake/README.md) | 3 |
| 003 | [Your First Program: Structure, Namespaces and Output](Day-003-Your-First-Program-Structure-Namespaces-and-Output/README.md) | 3 |
| 004 | [How C++ Becomes a Program: Preprocessor, Compiler and Linker](Day-004-How-C-Becomes-a-Program-Preprocessor-Compiler-and-Linker/README.md) | 3 |
| 005 | [Building Blocks: Tokens, Keywords, Identifiers and Naming Conventions](Day-005-Building-Blocks-Tokens-Keywords-Identifiers-and-Naming-Conventions/README.md) | 3 |

## Basics (Day 6 – Day 17)

_Variables and auto, fundamental types and their sizes, constants with const and constexpr, conversions and the four casts, every operator with precedence, input with cin and getline, formatted output with iomanip and std::format, cmath and random numbers._

| Day | Topic | Files |
|-----|-------|-------|
| 006 | [Variables, Initialization and auto](Day-006-Variables-Initialization-and-auto/README.md) | 3 |
| 007 | [Fundamental Data Types and Their Limits](Day-007-Fundamental-Data-Types-and-Their-Limits/README.md) | 3 |
| 008 | [Constants: const, constexpr, consteval and enum Constants](Day-008-Constants-const-constexpr-consteval-and-enum-Constants/README.md) | 3 |
| 009 | [Type Conversions and the Four C++ Casts](Day-009-Type-Conversions-and-the-Four-C-Casts/README.md) | 3 |
| 010 | [Arithmetic Operators, Integer Division and Overflow](Day-010-Arithmetic-Operators-Integer-Division-and-Overflow/README.md) | 3 |
| 011 | [Relational, Logical and Conditional Operators](Day-011-Relational-Logical-and-Conditional-Operators/README.md) | 3 |
| 012 | [Bitwise and Shift Operators](Day-012-Bitwise-and-Shift-Operators/README.md) | 3 |
| 013 | [Assignment Operators, Precedence and Evaluation Order](Day-013-Assignment-Operators-Precedence-and-Evaluation-Order/README.md) | 3 |
| 014 | [Input with cin, getline and Input Validation](Day-014-Input-with-cin-getline-and-Input-Validation/README.md) | 3 |
| 015 | [Formatted Output: iomanip and std::format](Day-015-Formatted-Output-iomanip-and-std-format/README.md) | 3 |
| 016 | [Math Functions and Random Numbers](Day-016-Math-Functions-and-Random-Numbers/README.md) | 3 |
| 017 | [Practice Day: Small Programs with the Basics](Day-017-Practice-Day-Small-Programs-with-the-Basics/README.md) | 3 |

## Control Flow (Day 18 – Day 25)

_Decisions with if, if with initializer, switch with fall-through and [[fallthrough]], while and do-while, for and range-based for, nested loops, break, continue and goto, and classic pattern and number programs._

| Day | Topic | Files |
|-----|-------|-------|
| 018 | [Decisions: if, else if and if with an Initializer](Day-018-Decisions-if-else-if-and-if-with-an-Initializer/README.md) | 3 |
| 019 | [The switch Statement and [[fallthrough]]](Day-019-The-switch-Statement-and-fallthrough/README.md) | 3 |
| 020 | [Loops: while and do-while](Day-020-Loops-while-and-do-while/README.md) | 3 |
| 021 | [Loops: for and Range-Based for](Day-021-Loops-for-and-Range-Based-for/README.md) | 3 |
| 022 | [Nested Loops, break, continue and goto](Day-022-Nested-Loops-break-continue-and-goto/README.md) | 3 |
| 023 | [Pattern Programs](Day-023-Pattern-Programs/README.md) | 3 |
| 024 | [Number Programs: Primes, Sieve, GCD, Perfect Numbers and Base Conversion](Day-024-Number-Programs-Primes-Sieve-GCD-Perfect-Numbers-and-Base-Conversion/README.md) | 3 |
| 025 | [Practice Day: Loop-Based Games and Simulations](Day-025-Practice-Day-Loop-Based-Games-and-Simulations/README.md) | 3 |

## Functions (Day 26 – Day 32)

_Declaring, defining and calling functions, parameters by value, reference, const reference and pointer, default arguments and overloading, inline and constexpr functions, recursion, static locals and storage duration, header files and multi-file programs._

| Day | Topic | Files |
|-----|-------|-------|
| 026 | [Functions: Declaration, Definition and Return Values](Day-026-Functions-Declaration-Definition-and-Return-Values/README.md) | 3 |
| 027 | [Parameter Passing: By Value, By Reference, By const Reference and By Pointer](Day-027-Parameter-Passing-By-Value-By-Reference-By-const-Reference-and-By-Pointer/README.md) | 3 |
| 028 | [Default Arguments and Function Overloading](Day-028-Default-Arguments-and-Function-Overloading/README.md) | 3 |
| 029 | [inline, constexpr Functions, Static Locals and Storage Duration](Day-029-inline-constexpr-Functions-Static-Locals-and-Storage-Duration/README.md) | 3 |
| 030 | [Recursion](Day-030-Recursion/README.md) | 3 |
| 031 | [Lambdas: Anonymous Functions](Day-031-Lambdas-Anonymous-Functions/README.md) | 3 |
| 032 | [Header Files and Multi-File Programs](Day-032-Header-Files-and-Multi-File-Programs/README.md) | 5 |

## Arrays and Strings (Day 33 – Day 39)

_C-style arrays and their pitfalls, std::array, std::vector in depth, 2D data, classic array algorithms, std::string and its operations, string_view, character handling and string streams._

| Day | Topic | Files |
|-----|-------|-------|
| 033 | [C-Style Arrays and std::array](Day-033-C-Style-Arrays-and-std-array/README.md) | 3 |
| 034 | [std::vector in Depth](Day-034-std-vector-in-Depth/README.md) | 3 |
| 035 | [Multi-Dimensional Data: Matrices and Grids](Day-035-Multi-Dimensional-Data-Matrices-and-Grids/README.md) | 3 |
| 036 | [Classic Array Algorithms: Searching, Sorting and Problems](Day-036-Classic-Array-Algorithms-Searching-Sorting-and-Problems/README.md) | 3 |
| 037 | [std::string: Creation, Operations and Searching](Day-037-std-string-Creation-Operations-and-Searching/README.md) | 3 |
| 038 | [string_view, Characters and String Streams](Day-038-string-view-Characters-and-String-Streams/README.md) | 3 |
| 039 | [Classic String Problems](Day-039-Classic-String-Problems/README.md) | 3 |

## Pointers and Memory (Day 40 – Day 46)

_Addresses and pointers, pointer arithmetic, references versus pointers, the stack and the heap, new and delete, dynamic arrays, memory bugs and sanitizers, RAII, and the smart pointers unique_ptr, shared_ptr and weak_ptr._

| Day | Topic | Files |
|-----|-------|-------|
| 040 | [Pointers: Addresses, Dereferencing and nullptr](Day-040-Pointers-Addresses-Dereferencing-and-nullptr/README.md) | 3 |
| 041 | [Pointer Arithmetic, Arrays and C Strings](Day-041-Pointer-Arithmetic-Arrays-and-C-Strings/README.md) | 3 |
| 042 | [References vs Pointers, and Function Pointers](Day-042-References-vs-Pointers-and-Function-Pointers/README.md) | 3 |
| 043 | [Dynamic Memory: Stack vs Heap, new and delete](Day-043-Dynamic-Memory-Stack-vs-Heap-new-and-delete/README.md) | 3 |
| 044 | [RAII and Smart Pointers: unique_ptr](Day-044-RAII-and-Smart-Pointers-unique-ptr/README.md) | 3 |
| 045 | [shared_ptr, weak_ptr and Choosing Ownership](Day-045-shared-ptr-weak-ptr-and-Choosing-Ownership/README.md) | 3 |
| 046 | [Memory Layout, Alignment and Debugging Memory Errors](Day-046-Memory-Layout-Alignment-and-Debugging-Memory-Errors/README.md) | 3 |

## Object-Oriented Programming (Day 47 – Day 62)

_Classes and objects, constructors and initializer lists, destructors, this and const members, static members, friends, operator overloading, copy and move semantics with the rules of three, five and zero, inheritance, virtual functions and polymorphism, abstract classes, multiple and virtual inheritance, RTTI, enum class, nested classes and composition._

| Day | Topic | Files |
|-----|-------|-------|
| 047 | [Classes and Objects: struct vs class, Members and Access](Day-047-Classes-and-Objects-struct-vs-class-Members-and-Access/README.md) | 3 |
| 048 | [Constructors: Default, Parameterized, Initializer Lists, Delegating and explicit](Day-048-Constructors-Default-Parameterized-Initializer-Lists-Delegating-and-explicit/README.md) | 3 |
| 049 | [Destructors, Object Lifetime and RAII Classes](Day-049-Destructors-Object-Lifetime-and-RAII-Classes/README.md) | 3 |
| 050 | [this, const Member Functions, mutable and Method Chaining](Day-050-this-const-Member-Functions-mutable-and-Method-Chaining/README.md) | 3 |
| 051 | [static Members, Friends and Singletons](Day-051-static-Members-Friends-and-Singletons/README.md) | 3 |
| 052 | [Operator Overloading I: Arithmetic, Comparison and the Spaceship Operator](Day-052-Operator-Overloading-I-Arithmetic-Comparison-and-the-Spaceship-Operator/README.md) | 3 |
| 053 | [Operator Overloading II: Streams, Subscript, Call, Increment and Conversions](Day-053-Operator-Overloading-II-Streams-Subscript-Call-Increment-and-Conversions/README.md) | 3 |
| 054 | [Copy Semantics: Copy Constructor, Copy Assignment and the Rule of Three](Day-054-Copy-Semantics-Copy-Constructor-Copy-Assignment-and-the-Rule-of-Three/README.md) | 3 |
| 055 | [Move Semantics: rvalue References, std::move and the Rules of Five and Zero](Day-055-Move-Semantics-rvalue-References-std-move-and-the-Rules-of-Five-and-Zero/README.md) | 3 |
| 056 | [Inheritance: Base and Derived Classes](Day-056-Inheritance-Base-and-Derived-Classes/README.md) | 3 |
| 057 | [Virtual Functions and Runtime Polymorphism](Day-057-Virtual-Functions-and-Runtime-Polymorphism/README.md) | 3 |
| 058 | [Abstract Classes, Interfaces and Object Slicing](Day-058-Abstract-Classes-Interfaces-and-Object-Slicing/README.md) | 3 |
| 059 | [Multiple Inheritance, the Diamond and Virtual Inheritance](Day-059-Multiple-Inheritance-the-Diamond-and-Virtual-Inheritance/README.md) | 3 |
| 060 | [RTTI: dynamic_cast and typeid, and Alternatives with std::variant](Day-060-RTTI-dynamic-cast-and-typeid-and-Alternatives-with-std-variant/README.md) | 3 |
| 061 | [enum class, Nested Types, Composition and Aggregation](Day-061-enum-class-Nested-Types-Composition-and-Aggregation/README.md) | 3 |
| 062 | [OOP Practice Day: A Smart Home Energy Manager](Day-062-OOP-Practice-Day-A-Smart-Home-Energy-Manager/README.md) | 3 |

## Templates and Generic Programming (Day 63 – Day 69)

_Function and class templates, argument deduction and CTAD, specialization and non-type parameters, variadic templates and fold expressions, perfect forwarding, concepts and requires, type traits and if constexpr, and CRTP for static polymorphism._

| Day | Topic | Files |
|-----|-------|-------|
| 063 | [Function Templates and Argument Deduction](Day-063-Function-Templates-and-Argument-Deduction/README.md) | 3 |
| 064 | [Class Templates, CTAD and Member Templates](Day-064-Class-Templates-CTAD-and-Member-Templates/README.md) | 3 |
| 065 | [Template Specialization and Non-Type Template Parameters](Day-065-Template-Specialization-and-Non-Type-Template-Parameters/README.md) | 3 |
| 066 | [Variadic Templates, Fold Expressions and Perfect Forwarding](Day-066-Variadic-Templates-Fold-Expressions-and-Perfect-Forwarding/README.md) | 3 |
| 067 | [Concepts and requires (C++20)](Day-067-Concepts-and-requires-C-20/README.md) | 3 |
| 068 | [Type Traits, if constexpr, decltype and SFINAE](Day-068-Type-Traits-if-constexpr-decltype-and-SFINAE/README.md) | 3 |
| 069 | [CRTP, Static Polymorphism and Policy-Based Design](Day-069-CRTP-Static-Polymorphism-and-Policy-Based-Design/README.md) | 3 |

## The Standard Template Library (Day 70 – Day 80)

_Iterators, sequence containers, ordered and unordered associative containers with custom comparators and hashes, container adapters, pair and tuple, the algorithm library, function objects and std::function, and C++20 ranges and views._

| Day | Topic | Files |
|-----|-------|-------|
| 070 | [STL Overview and Iterators](Day-070-STL-Overview-and-Iterators/README.md) | 3 |
| 071 | [Sequence Containers: vector, deque, list, forward_list and array](Day-071-Sequence-Containers-vector-deque-list-forward-list-and-array/README.md) | 3 |
| 072 | [Ordered Associative Containers: set, multiset, map and multimap](Day-072-Ordered-Associative-Containers-set-multiset-map-and-multimap/README.md) | 3 |
| 073 | [Unordered Containers and Custom Hash Functions](Day-073-Unordered-Containers-and-Custom-Hash-Functions/README.md) | 3 |
| 074 | [Container Adapters: stack, queue and priority_queue](Day-074-Container-Adapters-stack-queue-and-priority-queue/README.md) | 3 |
| 075 | [pair, tuple, Structured Bindings and std::tie](Day-075-pair-tuple-Structured-Bindings-and-std-tie/README.md) | 3 |
| 076 | [The Algorithm Library I: Searching, Counting, Sorting and Binary Search](Day-076-The-Algorithm-Library-I-Searching-Counting-Sorting-and-Binary-Search/README.md) | 3 |
| 077 | [The Algorithm Library II: Transforming, Removing, Partitioning and Numeric Algorithms](Day-077-The-Algorithm-Library-II-Transforming-Removing-Partitioning-and-Numeric-Algorithms/README.md) | 3 |
| 078 | [Function Objects, std::function, std::bind and std::invoke](Day-078-Function-Objects-std-function-std-bind-and-std-invoke/README.md) | 3 |
| 079 | [Ranges and Views (C++20)](Day-079-Ranges-and-Views-C-20/README.md) | 3 |
| 080 | [STL Practice Day: Solving Problems with Containers and Algorithms](Day-080-STL-Practice-Day-Solving-Problems-with-Containers-and-Algorithms/README.md) | 3 |

## Error Handling (Day 81 – Day 84)

_Exceptions and stack unwinding, the standard exception hierarchy and custom exceptions, exception safety guarantees and noexcept, and error handling without exceptions: error codes, std::optional, std::variant, std::any and std::expected._

| Day | Topic | Files |
|-----|-------|-------|
| 081 | [Exceptions: throw, try, catch and Stack Unwinding](Day-081-Exceptions-throw-try-catch-and-Stack-Unwinding/README.md) | 3 |
| 082 | [The Exception Hierarchy and Custom Exceptions](Day-082-The-Exception-Hierarchy-and-Custom-Exceptions/README.md) | 3 |
| 083 | [Exception Safety, noexcept and RAII](Day-083-Exception-Safety-noexcept-and-RAII/README.md) | 3 |
| 084 | [Error Handling without Exceptions: optional, variant, any and expected](Day-084-Error-Handling-without-Exceptions-optional-variant-any-and-expected/README.md) | 4 |

## Files and Streams (Day 85 – Day 88)

_Text files with fstream, binary files and serialisation, string streams and CSV processing, stream states and manipulators, and the std::filesystem library._

| Day | Topic | Files |
|-----|-------|-------|
| 085 | [Text Files with fstream](Day-085-Text-Files-with-fstream/README.md) | 3 |
| 086 | [Binary Files and Serialisation](Day-086-Binary-Files-and-Serialisation/README.md) | 3 |
| 087 | [String Streams, CSV Processing and Stream Manipulators](Day-087-String-Streams-CSV-Processing-and-Stream-Manipulators/README.md) | 3 |
| 088 | [The std::filesystem Library](Day-088-The-std-filesystem-Library/README.md) | 3 |

## Modern C++ Features (Day 89 – Day 94)

_std::chrono for time and dates, the <random> library, constexpr and consteval in depth, attributes, std::format, std::span and string_view revisited, and a tour of C++20 and C++23 features including modules, coroutines and three-way comparison._

| Day | Topic | Files |
|-----|-------|-------|
| 089 | [std::chrono: Durations, Clocks, Time Points and Calendars](Day-089-std-chrono-Durations-Clocks-Time-Points-and-Calendars/README.md) | 3 |
| 090 | [The random Library](Day-090-The-random-Library/README.md) | 3 |
| 091 | [constexpr, consteval, constinit and Compile-Time Programming](Day-091-constexpr-consteval-constinit-and-Compile-Time-Programming/README.md) | 3 |
| 092 | [Attributes, std::format, span and string_view Revisited](Day-092-Attributes-std-format-span-and-string-view-Revisited/README.md) | 3 |
| 093 | [C++20 and C++23 Tour: Three-Way Comparison, Designated Initializers, Coroutines and Modules](Day-093-C-20-and-C-23-Tour-Three-Way-Comparison-Designated-Initializers-Coroutines-and-Modules/README.md) | 4 |
| 094 | [Modern C++ Practice Day: A Meter Data Pipeline](Day-094-Modern-C-Practice-Day-A-Meter-Data-Pipeline/README.md) | 1 |

## Concurrency and Multithreading (Day 95 – Day 101)

_std::thread and std::jthread, data races and mutexes, deadlocks and lock types, condition variables, atomics and the memory model, futures, async and promises, latches, barriers and semaphores, and building a thread pool._

| Day | Topic | Files |
|-----|-------|-------|
| 095 | [Threads: std::thread, std::jthread and Passing Arguments](Day-095-Threads-std-thread-std-jthread-and-Passing-Arguments/README.md) | 3 |
| 096 | [Data Races, Mutexes and Lock Guards](Day-096-Data-Races-Mutexes-and-Lock-Guards/README.md) | 3 |
| 097 | [Condition Variables and the Producer–Consumer Pattern](Day-097-Condition-Variables-and-the-ProducerConsumer-Pattern/README.md) | 3 |
| 098 | [Atomics and the Memory Model](Day-098-Atomics-and-the-Memory-Model/README.md) | 3 |
| 099 | [Futures, std::async, std::promise and packaged_task](Day-099-Futures-std-async-std-promise-and-packaged-task/README.md) | 3 |
| 100 | [Latches, Barriers, Semaphores, call_once and thread_local](Day-100-Latches-Barriers-Semaphores-call-once-and-thread-local/README.md) | 3 |
| 101 | [Building a Thread Pool and Parallel Algorithms](Day-101-Building-a-Thread-Pool-and-Parallel-Algorithms/README.md) | 3 |

## Advanced C++ and Tooling (Day 102 – Day 109)

_The preprocessor, low-level features for embedded work (unions, bit-fields, volatile, placement new), undefined behaviour and sanitizers, build systems with Make and CMake, debugging with gdb and source_location, unit testing, performance, and idioms such as pImpl, type erasure and scope guards._

| Day | Topic | Files |
|-----|-------|-------|
| 102 | [The Preprocessor: Macros, Conditional Compilation and Include Guards](Day-102-The-Preprocessor-Macros-Conditional-Compilation-and-Include-Guards/README.md) | 3 |
| 103 | [Low-Level C++: Unions, Bit-Fields, volatile, Placement new and Alignment](Day-103-Low-Level-C-Unions-Bit-Fields-volatile-Placement-new-and-Alignment/README.md) | 3 |
| 104 | [Undefined Behaviour and Sanitizers](Day-104-Undefined-Behaviour-and-Sanitizers/README.md) | 3 |
| 105 | [Build Systems: Make and CMake for a Multi-Folder Project](Day-105-Build-Systems-Make-and-CMake-for-a-Multi-Folder-Project/README.md) | 5 |
| 106 | [Debugging: gdb, assert, Logging and std::source_location](Day-106-Debugging-gdb-assert-Logging-and-std-source-location/README.md) | 3 |
| 107 | [Unit Testing in C++](Day-107-Unit-Testing-in-C/README.md) | 3 |
| 108 | [Performance: Measuring, Cache-Friendly Code and Avoiding Copies](Day-108-Performance-Measuring-Cache-Friendly-Code-and-Avoiding-Copies/README.md) | 3 |
| 109 | [C++ Idioms: pImpl, Type Erasure, Scope Guards and NVI](Day-109-C-Idioms-pImpl-Type-Erasure-Scope-Guards-and-NVI/README.md) | 5 |

## Data Structures and Algorithms in C++ (Day 110 – Day 115)

_Generic linked lists with smart pointers, binary search trees, heaps and hash tables built by hand, sorting algorithms, graph algorithms (BFS, DFS, Dijkstra, topological sort, union-find, MST), dynamic programming, greedy algorithms and binary search on the answer._

| Day | Topic | Files |
|-----|-------|-------|
| 110 | [Complexity and a Generic Linked List with unique_ptr](Day-110-Complexity-and-a-Generic-Linked-List-with-unique-ptr/README.md) | 2 |
| 111 | [Binary Search Trees, Traversals and a Min-Heap by Hand](Day-111-Binary-Search-Trees-Traversals-and-a-Min-Heap-by-Hand/README.md) | 2 |
| 112 | [Sorting Algorithms Implemented as Templates](Day-112-Sorting-Algorithms-Implemented-as-Templates/README.md) | 2 |
| 113 | [Graph Algorithms: BFS, DFS, Topological Sort, Dijkstra and Union-Find](Day-113-Graph-Algorithms-BFS-DFS-Topological-Sort-Dijkstra-and-Union-Find/README.md) | 4 |
| 114 | [Dynamic Programming](Day-114-Dynamic-Programming/README.md) | 3 |
| 115 | [Greedy Algorithms, Two Pointers, Sliding Windows and Binary Search on the Answer](Day-115-Greedy-Algorithms-Two-Pointers-Sliding-Windows-and-Binary-Search-on-the-Answer/README.md) | 3 |

## Interview Preparation (Day 116 – Day 119)

_The most asked C++ concept questions with code proofs, output-prediction puzzles, classic coding problems on arrays, strings and math, and design problems such as a string class, a thread-safe singleton and an LRU cache._

| Day | Topic | Files |
|-----|-------|-------|
| 116 | [C++ Concept Questions with Code Proofs](Day-116-C-Concept-Questions-with-Code-Proofs/README.md) | 3 |
| 117 | [Output Prediction Puzzles](Day-117-Output-Prediction-Puzzles/README.md) | 3 |
| 118 | [Coding Problems I: Arrays, Strings, Bits and Math](Day-118-Coding-Problems-I-Arrays-Strings-Bits-and-Math/README.md) | 3 |
| 119 | [Coding Problems II: Design Questions in C++](Day-119-Coding-Problems-II-Design-Questions-in-C/README.md) | 3 |

---

Made with ❤️ by **Prasanna Kumar Pandey** · [github.com/prasanna-kumar-pandey](https://github.com/prasanna-kumar-pandey)
