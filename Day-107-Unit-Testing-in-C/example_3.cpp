// Day 107 · Unit Testing in C++
// How a GoogleTest test file looks (reference, needs the library)
// Compile: g++ -std=c++20 -Wall -Wextra example_3.cpp -o example_3
// Run:     ./example_3      (Windows: example_3.exe)
// NORUN
// This file shows the GoogleTest style. To build it, add GoogleTest with CMake:
//   include(FetchContent)
//   FetchContent_Declare(googletest URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.zip)
//   FetchContent_MakeAvailable(googletest)
//   add_executable(tests tests.cpp)
//   target_link_libraries(tests GTest::gtest_main)
//   include(GoogleTest)
//   gtest_discover_tests(tests)
// then: cmake --build build && ctest --test-dir build
//
// #include <gtest/gtest.h>
// double bill(double units);
//
// TEST(Bill, ZeroUnits)       { EXPECT_DOUBLE_EQ(bill(0), 0); }
// TEST(Bill, SlabBoundary)    { EXPECT_NEAR(bill(101), 305, 1e-9); }
// TEST(Bill, NegativeThrows)  { EXPECT_THROW(bill(-1), std::invalid_argument); }
//
// class MeterTest : public ::testing::Test {          // a fixture: shared set-up for several tests
// protected:
//     void SetUp() override { /* create objects */ }
// };
// TEST_F(MeterTest, StartsAtZero) { /* ... */ }
int main() {}
