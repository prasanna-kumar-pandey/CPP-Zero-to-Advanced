// Day 035 · Multi-Dimensional Data: Matrices and Grids
// A jagged 2D vector: seats per row and a game grid
// Compile: g++ -std=c++20 -Wall -Wextra example_3.cpp -o example_3
// Run:     ./example_3      (Windows: example_3.exe)
#include <iostream>
#include <string>
#include <vector>

int main() {
    std::vector<std::vector<char>> hall{std::vector<char>(6, '.'), std::vector<char>(8, '.'), std::vector<char>(10, '.')};
    hall[0][2] = hall[1][4] = hall[1][5] = hall[2][9] = 'X';
    int free = 0;
    for (std::size_t r = 0; r < hall.size(); ++r) {
        std::cout << "row " << static_cast<char>('A' + r) << ": ";
        for (char s : hall[r]) { std::cout << s; free += s == '.'; }
        std::cout << " (" << hall[r].size() << " seats)\n";
    }
    std::cout << free << " seats free\n";

    std::vector<std::string> board{"#########", "#S..#...#", "#.#.#.#E#", "#...#...#", "#########"};
    for (std::size_t r = 0; r < board.size(); ++r)
        for (std::size_t c = 0; c < board[r].size(); ++c)
            if (board[r][c] == 'S' || board[r][c] == 'E') std::cout << board[r][c] << " at (" << r << ", " << c << ")\n";
}
