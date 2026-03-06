#include <iostream>
#include "stack/Stack.h"

int main() {
    try {
        Stack<int> s;   // ← Stack<int> — same as before, just explicit now

        s.push(10);
        s.push(20);
        s.push(30);

        std::cout << "Top: "  << s.top()  << "\n";  // same output
        std::cout << "Size: " << s.size() << "\n";  // same output

    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
        return 1;
    }

    return 0;
}