#include "Color.h"

namespace Color {
    const std::string RESET = "\033[0m";
    const std::string BOLD  = "\033[1m";
    const std::string DIM   = "\033[2m";

    const std::string P1    = "\033[1;36m"; // Bright Cyan
    const std::string P2    = "\033[1;33m"; // Bright Yellow
    const std::string P3    = "\033[1;32m"; // Bright Green
    const std::string P4    = "\033[1;35m"; // Bright Magenta

    std::string getPlayerColor(int playerIndex) {
        switch (playerIndex) {
            case 0: return P1;
            case 1: return P2;
            case 2: return P3;
            case 3: return P4;
            default: return BOLD;
        }
    }

    std::string getTileColor(int tilePos) {
        switch (tilePos) {
            // Corners
            case 0:  return "\033[1;32m";     // Start - Bright Green
            case 10: return "\033[1;37m";     // Prison - Bright White
            case 20: return "\033[1;36m";     // Vacation - Bright Cyan
            case 30: return "\033[1;31m";     // Go to Prison - Bright Red

            // Taxes
            case 4:
            case 38: return "\033[38;5;203m"; // Taxes - Coral Red

            // Cards
            case 2:
            case 17:
            case 33: return "\033[38;5;220m"; // Treasure - Gold
            case 8:
            case 22:
            case 36: return "\033[38;5;177m"; // Surprise - Light Purple

            // Airports & Utilities
            case 5:
            case 15:
            case 25:
            case 35: return "\033[38;5;159m"; // Airports - Ice Blue
            case 12:
            case 27: return "\033[38;5;250m"; // Utilities - Silver

            // City Country Groups
            case 1:
            case 3:  return "\033[38;5;130m"; // Brazil - Brown
            case 6:
            case 7:
            case 9:  return "\033[38;5;117m"; // Israel - Sky Blue
            case 11:
            case 13:
            case 14: return "\033[38;5;212m"; // Italy - Pink
            case 16:
            case 18:
            case 19: return "\033[38;5;208m"; // Germany - Orange
            case 21:
            case 23:
            case 24: return "\033[38;5;196m"; // China - Red
            case 26:
            case 28:
            case 29: return "\033[38;5;226m"; // France - Yellow
            case 31:
            case 32:
            case 34: return "\033[38;5;40m";  // UK - Green
            case 37:
            case 39: return "\033[38;5;33m";  // USA - Royal Blue

            default: return "";
        }
    }
}
