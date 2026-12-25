// Day 074 · Container Adapters: stack, queue and priority_queue
// stack: balanced brackets and postfix evaluation
// Compile: g++ -std=c++20 -Wall -Wextra example_1.cpp -o example_1
// Run:     ./example_1      (Windows: example_1.exe)
#include <iostream>
#include <sstream>
#include <stack>
#include <string>

bool balanced(const std::string& s) {
    std::stack<char> st;
    const std::string open = "([{", close = ")]}";
    for (char c : s) {
        if (open.find(c) != std::string::npos) st.push(c);
        else if (auto p = close.find(c); p != std::string::npos) {
            if (st.empty() || st.top() != open[p]) return false;
            st.pop();
        }
    }
    return st.empty();
}

double postfix(const std::string& expr) {
    std::stack<double> st;
    std::istringstream in(expr);
    for (std::string tok; in >> tok;) {
        if (tok.size() == 1 && std::string("+-*/").find(tok[0]) != std::string::npos) {
            double b = st.top(); st.pop();
            double a = st.top(); st.pop();
            st.push(tok[0] == '+' ? a + b : tok[0] == '-' ? a - b : tok[0] == '*' ? a * b : a / b);
        } else st.push(std::stod(tok));
    }
    return st.top();
}

int main() {
    for (std::string s : {"{[()()]}", "([)]", "((", "v*(i+r)-[p/q]"}) std::cout << s << " balanced? " << std::boolalpha << balanced(s) << '\n';
    std::cout << "5 1 2 + 4 * + 3 - = " << postfix("5 1 2 + 4 * + 3 -") << ", 230 10 * 0.9 * = " << postfix("230 10 * 0.9 *") << '\n';
}
