#ifndef CLI_CONTROLLER_H
#define CLI_CONTROLLER_H

#include "Game.h"

class CLIController {
private:
    Game game;

    void displayMainMenu() const;
    void showRules() const;
    void showOOPConcepts() const;
    void runOOPTests();
    void startNewGameFlow();
    void playTurnLoop();
    void handleTradeFlow();
    std::vector<int> selectPropertiesFromPlayer(int playerIndex, const std::string& label);

    int getValidatedInt(int minVal, int maxVal, const std::string& prompt);
    void waitForEnter(const std::string& message = "Press Enter to continue...") const;

public:
    CLIController();
    void run();
};

#endif // CLI_CONTROLLER_H
