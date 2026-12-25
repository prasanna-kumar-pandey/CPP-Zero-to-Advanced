# Day 002 · Setting Up: Compiler, Editor, Build Commands and CMake

_Introduction_

## Install a compiler
| OS | Compiler |
|----|----------|
| Windows | **MSYS2** (`pacman -S mingw-w64-ucrt-x86_64-gcc`) or **Visual Studio 2022** (MSVC) |
| Linux | `sudo apt install build-essential` (g++) or clang |
| macOS | `xcode-select --install` (clang) |
Check: `g++ --version` (GCC 13+ or Clang 17+ recommended for C++20).

## Editors / IDEs
**VS Code** + "C/C++" extension (+ CMake Tools), **CLion**, **Visual Studio**, Code::Blocks. Online: Compiler Explorer (godbolt.org) shows the generated assembly.

## Compiling by hand
```
g++ -std=c++20 -Wall -Wextra -g hello.cpp -o hello
./hello                      (Windows: hello.exe)
```
| Flag | Meaning |
|------|---------|
| `-std=c++20` | language standard |
| `-Wall -Wextra -Wpedantic` | warnings (always use them) |
| `-g` | debug information for gdb |
| `-O2` | optimise for speed |
| `-fsanitize=address,undefined` | catch memory errors and undefined behaviour at run time |

## CMake: the standard build tool
A `CMakeLists.txt` describes the project; CMake generates Makefiles or Visual Studio projects:
```
cmake -S . -B build
cmake --build build
./build/app
```

## Examples

### Example 1: A program that reports compiler details  ([`example_1.cpp`](example_1.cpp))

```cpp
#include <climits>
#include <iostream>

int main() {
#if defined(__clang__)
    std::cout << "compiler: Clang " << __clang_major__ << "." << __clang_minor__ << '\n';
#elif defined(__GNUC__)
    std::cout << "compiler: GCC " << __GNUC__ << "." << __GNUC_MINOR__ << '\n';
#elif defined(_MSC_VER)
    std::cout << "compiler: MSVC " << _MSC_VER << '\n';
#endif
    std::cout << "C++ standard value: " << __cplusplus << '\n';
    std::cout << "bits in a byte: " << CHAR_BIT << ", sizeof(void*): " << sizeof(void*) << " bytes ("
              << sizeof(void*) * CHAR_BIT << "-bit program)\n";
    std::cout << "compiled on " << __DATE__ << '\n';
}
```

### A minimal CMake project  ([`CMakeLists.txt`](CMakeLists.txt))

```cmake
cmake_minimum_required(VERSION 3.20)
project(EnergyTools VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if (MSVC)
    add_compile_options(/W4)
else()
    add_compile_options(-Wall -Wextra -Wpedantic)
endif()

add_executable(app main.cpp)
```

### The program built by CMakeLists.txt  ([`main.cpp`](main.cpp))

```cpp
#include <iostream>

int main() {
    std::cout << "Built with CMake: cmake -S . -B build && cmake --build build\n";
    std::cout << "or directly:      g++ -std=c++20 main.cpp -o app\n";
}
```

## Practice

1. Compile a program with and without `-Wall` after adding an unused variable. What changes?
2. Build the CMake example with `cmake -S . -B build && cmake --build build`.
3. Open your program on godbolt.org and look at the assembly with `-O0` and `-O2`.
4. Run a program with `-fsanitize=address` that reads outside an array. What happens?

---

[⬅ Day 001](../Day-001-What-is-C-and-Why-Learn-It/README.md) · [🏠 Home](../README.md) · [Day 003 ➡](../Day-003-Your-First-Program-Structure-Namespaces-and-Output/README.md)
