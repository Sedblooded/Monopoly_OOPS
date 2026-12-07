#ifndef GAME_H
#define GAME_H

#include <string>
#include <vector>
#include <random>
#include "Board.h"
#include "Player.h"
#include "Dice.h"
#include "TradeOffer.h"

enum class TurnStage {
    START_TURN,
    JAIL_CHOICE,
    AWAITING_ROLL,
    BUY_DECISION,
    TURN_FINISHED,
    GAME_OVER
};

class Game {
private:
    Board board;
    Player players[4];
    int playerCount;
    int currentPlayerIndex;
    int currentTurn;
    int totalIndividualTurns;
    const int maxIndividualTurns;
    Dice dice;
    int lastDie1;
    int lastDie2;
    int lastDiceTotal;
    std::string lastAction;
    std::string promptMessage;
    bool gameOver;
    std::string winnerAnnouncement;
    TurnStage stage;

    std::mt19937 cardRng;
    std::vector<int> treasureDeck;
    size_t treasureDeckIndex;
    std::vector<int> surpriseDeck;
    size_t surpriseDeckIndex;

    void initCardDecks();
    int drawTreasureCard();
    int drawSurpriseCard();
    void updateBoardDisplay();
    void resolveTileLanding(int pos, bool allowCardDraw);
    void applyTreasureCard();
    void applySurpriseCard();
    void handleRent(Property* prop);
    void handleTax(int amount, const std::string& taxName);

public:
    Game();

    // Setup
    bool setPlayerCount(int count);
    bool setPlayerName(int index, const std::string& name);
    void startNewGame();

    // State queries
    bool isGameOver() const;
    TurnStage getStage() const;
    const Board& getBoard() const;
    int getPlayerCount() const;
    int getCurrentPlayerIndex() const;
    int getCurrentTurn() const;
    const Player& getPlayer(int index) const;
    Player& getPlayer(int index);
    const Player& getCurrentPlayer() const;
    Player& getCurrentPlayer();
    int getLastDie1() const;
    int getLastDie2() const;
    int getLastDiceTotal() const;
    std::string getLastAction() const;
    std::string getPromptMessage() const;
    std::string getWinnerAnnouncement() const;

    // Turn Actions
    bool processJailChoice(bool payFine);
    int rollAndMove();
    bool isCurrentTilePurchasableAndAvailable() const;
    bool canAffordCurrentTile() const;
    bool buyCurrentTile();
    void skipCurrentTilePurchase();
    void endTurn();
    void declareBankruptcy(int playerIndex);
    void checkGameEndConditions();

    // Trading
    std::vector<int> getOwnedPropertyPositions(int playerIndex) const;
    bool validateTrade(const TradeOffer& offer) const;
    bool executeTrade(const TradeOffer& offer);

    // Manual test helper to simulate transactions and test operators
    void awardCash(int playerIndex, int amount);
    void deductCash(int playerIndex, int amount);
};

#endif // GAME_H
