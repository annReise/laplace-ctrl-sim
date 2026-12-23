#include "system_model.hpp"
#include <iostream>

int main() {
    std::cout << "--- Case 1: Underdamped ---\n";
    SystemModel underdamped(1.0, 1.0, 4.0);
    underdamped.printSummary();

    std::cout << "\n--- Case 2: Critically Damped ---\n";
    SystemModel critical(1.0, 4.0, 4.0);
    critical.printSummary();

    std::cout << "\n--- Case 3: Overdamped ---\n";
    SystemModel overdamped(1.0, 5.0, 4.0);
    overdamped.printSummary();

    return 0;
}