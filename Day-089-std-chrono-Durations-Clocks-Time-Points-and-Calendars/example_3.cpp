// Day 089 · std::chrono: Durations, Clocks, Time Points and Calendars
// C++20 calendar dates: days between dates, weekdays and due dates
// Compile: g++ -std=c++20 -Wall -Wextra example_3.cpp -o example_3
// Run:     ./example_3      (Windows: example_3.exe)
#include <chrono>
#include <iostream>

int main() {
    using namespace std::chrono;
    year_month_day billDate = 2026y / November / 29d;
    year_month_day examDate = 2027y / January / 13d;
    auto gap = sys_days(examDate) - sys_days(billDate);
    std::cout << "days until the exam: " << gap.count() << '\n';
    weekday wd{sys_days(billDate)};
    std::cout << "29 Nov 2026 weekday index (0 = Sunday): " << wd.c_encoding() << '\n';
    year_month_day due = sys_days(billDate) + days(15);
    std::cout << "bill due on " << static_cast<int>(due.year()) << '-' << static_cast<unsigned>(due.month()) << '-' << static_cast<unsigned>(due.day()) << '\n';
    std::cout << std::boolalpha << "2028 is a leap year: " << year(2028).is_leap() << ", Feb 2027 last day: " << static_cast<unsigned>((2027y / February / last).day()) << '\n';
    auto nextMonth = billDate.year() / (billDate.month() + months(1)) / billDate.day();
    std::cout << "one month later: " << static_cast<unsigned>(nextMonth.month()) << '/' << static_cast<unsigned>(nextMonth.day()) << " valid " << nextMonth.ok() << '\n';
}
