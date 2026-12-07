#include <iostream>
#include <exception>
#include "CLIController.h"

int main() {
    try {
        CLIController app;
        app.run();
    } catch (const std::exception& e) {
        std::cerr << "\n[Fatal Error] " << e.what() << "\n";
        return 1;
    } catch (...) {
        std::cerr << "\n[Fatal Error] An unexpected error occurred.\n";
        return 1;
    }
    return 0;
}
