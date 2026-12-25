#include "SistemLaundry.h"
#include <exception>
#include <iostream>

int main() {
    try {
        SistemLaundry system;
        system.run();
    } catch (const std::exception& e) {
        std::cerr << "Program berhenti: " << e.what() << '\n';
        return 1;
    }
    return 0;
}
