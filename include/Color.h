#ifndef COLOR_H
#define COLOR_H

#include <string>

namespace Color {
    extern const std::string RESET;
    extern const std::string BOLD;
    extern const std::string DIM;

    // Player specific colors:
    // P1: Bright Cyan
    // P2: Bright Yellow
    // P3: Bright Green
    // P4: Bright Magenta
    extern const std::string P1;
    extern const std::string P2;
    extern const std::string P3;
    extern const std::string P4;

    std::string getPlayerColor(int playerIndex);
    std::string getTileColor(int tilePos);
}

#endif // COLOR_H
