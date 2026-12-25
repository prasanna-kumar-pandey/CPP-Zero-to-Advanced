// Day 087 · String Streams, CSV Processing and Stream Manipulators
// ostringstream for building text and std::quoted for fields with spaces
// Compile: g++ -std=c++20 -Wall -Wextra example_2.cpp -o example_2
// Run:     ./example_2      (Windows: example_2.exe)
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>

int main() {
    std::ostringstream os;
    os << "P=" << std::fixed << std::setprecision(2) << 2823.625 << "W;pf=" << 0.8 << ";hex=" << std::hex << std::showbase << 255;
    std::string msg = os.str();
    std::cout << "built: " << msg << " (" << msg.size() << " chars)\n";

    std::stringstream ss;
    ss << std::quoted("Sector 7, Kurukshetra") << ' ' << std::quoted("Asha \"AJ\" Jain") << ' ' << 42;
    std::cout << "written: " << ss.str() << '\n';
    std::string place, name;
    int n;
    ss >> std::quoted(place) >> std::quoted(name) >> n;          // reads back with spaces and escaped quotes
    std::cout << "read back: [" << place << "] [" << name << "] [" << n << "]\n";
    std::istringstream in("  12   34\n56");
    int a, b, c;
    in >> a >> b >> std::ws >> c;
    std::cout << a + b + c << '\n';
}
