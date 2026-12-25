cmake_minimum_required(VERSION 3.20)
project(GridStats LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(stats src/stats.cpp)
target_include_directories(stats PUBLIC include)
target_compile_options(stats PRIVATE
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall -Wextra -Wpedantic>
    $<$<CXX_COMPILER_ID:MSVC>:/W4>)

add_executable(app src/main.cpp)
target_link_libraries(app PRIVATE stats)

# cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
# cmake --build build
# ./build/app        (Windows: build\Release\app.exe)
