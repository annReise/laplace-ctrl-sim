#include "system_model.hpp"
#include <iostream>
#include <fstream>

// int main() {
//     std::cout << "--- Case 1: Underdamped ---\n";
//     SystemModel underdamped(1.0, 1.0, 4.0);
//     underdamped.printSummary();

//     std::cout << "\n--- Case 2: Critically Damped ---\n";
//     SystemModel critical(1.0, 4.0, 4.0);
//     critical.printSummary();

//     std::cout << "\n--- Case 3: Overdamped ---\n";
//     SystemModel overdamped(1.0, 5.0, 4.0);
//     overdamped.printSummary();

//     return 0;
// }

int main() {
    SystemModel underdamped(1.0, 1.0, 4.0);
    SystemModel critical(1.0, 4.0, 4.0);
    SystemModel overdamped(1.0, 5.0, 4.0);
    
    std::ofstream file("response.csv");
    if (!file.is_open()) {
        std::cerr << "Failed to open file for writing.\n";
        return 1;
    }

    file << "time, input, underdamped, critical, overdamped\n";

    const double dt = 0.01;
    const double t_end = 10.0;
    const double step_input = 1.0;

    for (double t = 0.0; t <= t_end; t += dt){
        double y_under = underdamped.step(step_input, dt);
        double y_crit = critical.step(step_input, dt);
        double y_over = overdamped.step(step_input, dt);

        file << t << ", " << step_input << ", " 
            << y_under << ", " << y_crit << ", " << y_over << "\n";
    }
    file.close();
    std::cout << "Simulation complete. Results written to response.csv\n";
    return 0;
}