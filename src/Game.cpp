#include "Game.h"
#include <algorithm>
#include <chrono>
#include <sstream>
#include <stdexcept>

Game::Game()
    : playerCount(2), currentPlayerIndex(0), currentTurn(1),
      totalIndividualTurns(0), maxIndividualTurns(100),
      lastDie1(0), lastDie2(0), lastDiceTotal(0),
      lastAction("New game initialized. Press Enter to roll!"),
      promptMessage("Press Enter to roll the dice."),
      gameOver(false), winnerAnnouncement(""),
      stage(TurnStage::AWAITING_ROLL),
      treasureDeckIndex(0), surpriseDeckIndex(0) {
    std::random_device rd;
    unsigned seed = rd() ^ static_cast<unsigned>(std::chrono::high_resolution_clock::now().time_since_epoch().count());
    cardRng.seed(seed);
    initCardDecks();
}

void Game::initCardDecks() {
    treasureDeck = {0, 1, 2, 3, 4, 5};
    surpriseDeck = {0, 1, 2, 3, 4, 5};
    std::shuffle(treasureDeck.begin(), treasureDeck.end(), cardRng);
    std::shuffle(surpriseDeck.begin(), surpriseDeck.end(), cardRng);
    treasureDeckIndex = 0;
    surpriseDeckIndex = 0;
}

int Game::drawTreasureCard() {
    if (treasureDeckIndex >= treasureDeck.size()) {
        std::shuffle(treasureDeck.begin(), treasureDeck.end(), cardRng);
        treasureDeckIndex = 0;
    }
    return treasureDeck[treasureDeckIndex++];
}

int Game::drawSurpriseCard() {
    if (surpriseDeckIndex >= surpriseDeck.size()) {
        std::shuffle(surpriseDeck.begin(), surpriseDeck.end(), cardRng);
        surpriseDeckIndex = 0;
    }
    return surpriseDeck[surpriseDeckIndex++];
}

bool Game::setPlayerCount(int count) {
    if (count >= 2 && count <= 4) {
        playerCount = count;
        return true;
    }
    return false;
}

bool Game::setPlayerName(int index, const std::string& name) {
    if (index >= 0 && index < playerCount && !name.empty()) {
        players[index].setName(name);
        return true;
    }
    return false;
}

void Game::startNewGame() {
    currentTurn = 1;
    totalIndividualTurns = 0;
    currentPlayerIndex = 0;
    gameOver = false;
    winnerAnnouncement = "";
    lastDie1 = 0;
    lastDie2 = 0;
    lastDiceTotal = 0;

    for (int i = 0; i < playerCount; ++i) {
        players[i] = Player(players[i].getName(), 1500);
    }
    for (int i = 0; i < 4; ++i) {
        board.clearPlayerProperties(i);
    }
    initCardDecks();

    lastAction = "Game started with " + std::to_string(playerCount) + " players.";
    stage = TurnStage::AWAITING_ROLL;
    promptMessage = players[currentPlayerIndex].getName() + "'s turn. Press Enter to roll the dice.";
    updateBoardDisplay();
}

bool Game::isGameOver() const {
    return gameOver;
}

TurnStage Game::getStage() const {
    return stage;
}

const Board& Game::getBoard() const {
    return board;
}

int Game::getPlayerCount() const {
    return playerCount;
}

int Game::getCurrentPlayerIndex() const {
    return currentPlayerIndex;
}

int Game::getCurrentTurn() const {
    return currentTurn;
}

const Player& Game::getPlayer(int index) const {
    if (index < 0 || index >= playerCount) {
        throw std::out_of_range("Player index out of range.");
    }
    return players[index];
}

Player& Game::getPlayer(int index) {
    if (index < 0 || index >= playerCount) {
        throw std::out_of_range("Player index out of range.");
    }
    return players[index];
}

const Player& Game::getCurrentPlayer() const {
    return players[currentPlayerIndex];
}

Player& Game::getCurrentPlayer() {
    return players[currentPlayerIndex];
}

int Game::getLastDie1() const {
    return lastDie1;
}

int Game::getLastDie2() const {
    return lastDie2;
}

int Game::getLastDiceTotal() const {
    return lastDiceTotal;
}

std::string Game::getLastAction() const {
    return lastAction;
}

std::string Game::getPromptMessage() const {
    return promptMessage;
}

std::string Game::getWinnerAnnouncement() const {
    return winnerAnnouncement;
}

void Game::updateBoardDisplay() {
    board.setDisplayContext(players, playerCount, currentTurn, currentPlayerIndex,
                            lastDie1, lastDie2, lastAction, promptMessage);
}

bool Game::processJailChoice(bool payFine) {
    Player& p = players[currentPlayerIndex];
    if (!p.isInPrison()) return true;

    if (payFine) {
        if (p.canAfford(50)) {
            p.pay(50);
            p.resetPrisonStatus();
            lastAction = p.getName() + " paid $50 fine and is released from prison.";
            stage = TurnStage::AWAITING_ROLL;
            promptMessage = p.getName() + " is free. Press Enter to roll dice.";
            updateBoardDisplay();
            return true;
        } else {
            promptMessage = "Cannot afford $50 fine. You must skip this turn.";
            p.incrementPrisonTurns();
            stage = TurnStage::TURN_FINISHED;
            updateBoardDisplay();
            return false;
        }
    } else {
        p.incrementPrisonTurns();
        lastAction = p.getName() + " chose to stay in prison and skipped turn ("
                     + std::to_string(p.getPrisonTurnsSkipped()) + "/2 skips).";
        stage = TurnStage::TURN_FINISHED;
        promptMessage = "Turn skipped. Press Enter to proceed to next player.";
        updateBoardDisplay();
        return false;
    }
}

int Game::rollAndMove() {
    Player& p = players[currentPlayerIndex];
    lastDiceTotal = dice.roll();
    lastDie1 = dice.getDie1();
    lastDie2 = dice.getDie2();

    int oldPos = p.getPosition();
    int newPos = (oldPos + lastDiceTotal) % 40;

    std::string startBonusMsg = "";
    if (oldPos + lastDiceTotal >= 40) {
        p.receive(200);
        startBonusMsg = " " + p.getName() + " passed Start and collected $200!";
    }

    p.moveTo(newPos);
    Tile& destination = board.getTile(newPos);

    lastAction = p.getName() + " rolled " + std::to_string(lastDie1) + "+"
                 + std::to_string(lastDie2) + "=" + std::to_string(lastDiceTotal)
                 + " and moved to " + destination.getFullName() + "." + startBonusMsg;

    resolveTileLanding(newPos, true);

    updateBoardDisplay();
    return lastDiceTotal;
}

void Game::resolveTileLanding(int pos, bool allowCardDraw) {
    Player& p = players[currentPlayerIndex];
    Tile& destination = board.getTile(pos);

    if (destination.isPurchasable()) {
        Property* prop = destination.getProperty();
        if (!prop->isOwned()) {
            if (p.canAfford(prop->getPurchasePrice())) {
                stage = TurnStage::BUY_DECISION;
                promptMessage = destination.getFullName() + " is unowned ($"
                                + std::to_string(prop->getPurchasePrice())
                                + "). Enter 1 to Buy, 2 to Skip: ";
            } else {
                stage = TurnStage::TURN_FINISHED;
                promptMessage = destination.getFullName() + " is unowned, but "
                                + p.getName() + " cannot afford it ($"
                                + std::to_string(prop->getPurchasePrice())
                                + "). Press Enter to finish.";
            }
        } else if (prop->getOwnerIndex() != currentPlayerIndex) {
            handleRent(prop);
        } else {
            lastAction += " " + p.getName() + " landed on their own property. No rent due.";
            stage = TurnStage::TURN_FINISHED;
            promptMessage = "Press Enter to finish turn.";
        }
    } else {
        switch (destination.getType()) {
            case TileType::START:
                stage = TurnStage::TURN_FINISHED;
                promptMessage = "Landed on Start! Press Enter to finish turn.";
                break;
            case TileType::TAX_EARNINGS:
                handleTax(p.getCash() / 10, "Earnings Tax (10%)");
                break;
            case TileType::TAX_PREMIUM:
                handleTax(75, "Premium Tax ($75)");
                break;
            case TileType::TREASURE:
                if (allowCardDraw) {
                    applyTreasureCard();
                } else {
                    stage = TurnStage::TURN_FINISHED;
                    promptMessage = "Press Enter to finish turn.";
                }
                break;
            case TileType::SURPRISE:
                if (allowCardDraw) {
                    applySurpriseCard();
                } else {
                    stage = TurnStage::TURN_FINISHED;
                    promptMessage = "Press Enter to finish turn.";
                }
                break;
            case TileType::PRISON:
                lastAction += " Just visiting prison.";
                stage = TurnStage::TURN_FINISHED;
                promptMessage = "Just visiting prison. Press Enter to finish turn.";
                break;
            case TileType::GO_TO_PRISON:
                p.moveTo(10);
                p.setInPrison(true);
                lastAction = p.getName() + " landed on Go to Prison and was sent directly to Jail!";
                stage = TurnStage::TURN_FINISHED;
                promptMessage = "Sent to prison! Press Enter to finish turn.";
                break;
            case TileType::VACATION:
                lastAction += " Relaxing on Vacation. No action.";
                stage = TurnStage::TURN_FINISHED;
                promptMessage = "On Vacation. Press Enter to finish turn.";
                break;
            default:
                stage = TurnStage::TURN_FINISHED;
                promptMessage = "Press Enter to finish turn.";
                break;
        }
    }
}

void Game::handleRent(Property* prop) {
    if (!prop) {
        throw std::invalid_argument("Null property passed to handleRent.");
    }
    Player& visitor = players[currentPlayerIndex];
    int ownerIdx = prop->getOwnerIndex();
    if (ownerIdx < 0 || ownerIdx >= playerCount) {
        throw std::out_of_range("Invalid property owner index during rent calculation.");
    }
    Player& owner = players[ownerIdx];

    int ownedAirports = board.getOwnedAirportsCount(ownerIdx);
    int ownedUtils = board.getOwnedUtilitiesCount(ownerIdx);
    int rent = prop->calculateRent(ownedAirports, ownedUtils, lastDiceTotal);

    if (visitor.canAfford(rent)) {
        visitor.pay(rent);
        owner.receive(rent);
        lastAction += " Paid $" + std::to_string(rent) + " rent to " + owner.getName() + ".";
        stage = TurnStage::TURN_FINISHED;
        promptMessage = "Rent paid. Press Enter to finish turn.";
    } else {
        // Bankruptcy to owner
        int remaining = visitor.getCash();
        visitor.pay(remaining);
        owner.receive(remaining);
        lastAction += " " + visitor.getName() + " cannot afford rent of $" + std::to_string(rent)
                     + " and went bankrupt!";
        declareBankruptcy(currentPlayerIndex);
    }
}

void Game::handleTax(int amount, const std::string& taxName) {
    Player& p = players[currentPlayerIndex];
    if (p.canAfford(amount)) {
        p.pay(amount);
        lastAction += " Paid " + taxName + " of $" + std::to_string(amount) + ".";
        stage = TurnStage::TURN_FINISHED;
        promptMessage = "Tax paid. Press Enter to finish turn.";
    } else {
        lastAction += " Cannot afford " + taxName + " and went bankrupt!";
        declareBankruptcy(currentPlayerIndex);
    }
}

void Game::applyTreasureCard() {
    Player& p = players[currentPlayerIndex];
    int choice = drawTreasureCard();

    switch (choice) {
        case 0:
            p.receive(50);
            lastAction += " Treasure: Bank error in your favor! Collected $50.";
            break;
        case 1:
            p.receive(100);
            lastAction += " Treasure: Global investment prize! Collected $100.";
            break;
        case 2:
            p.receive(150);
            lastAction += " Treasure: Consultancy dividend! Collected $150.";
            break;
        case 3:
            p.receive(200);
            lastAction += " Treasure: Major contract reward! Collected $200.";
            break;
        case 4: {
            int collected = 0;
            for (int i = 0; i < playerCount; ++i) {
                if (i != currentPlayerIndex && players[i].isActive() && players[i].canAfford(50)) {
                    players[i].pay(50);
                    collected += 50;
                }
            }
            p.receive(collected);
            lastAction += " Treasure: Birthday gift! Collected $" + std::to_string(collected) + " from other players.";
            break;
        }
        case 5: {
            int propCount = 0;
            for (int t = 0; t < 40; ++t) {
                Property* pd = board.getPropertyAt(t);
                if (pd && pd->getOwnerIndex() == currentPlayerIndex) {
                    propCount++;
                }
            }
            int bonus = std::min(100, propCount * 25);
            p.receive(bonus);
            lastAction += " Treasure: Property rebate! Collected $" + std::to_string(bonus) + ".";
            break;
        }
    }
    stage = TurnStage::TURN_FINISHED;
    promptMessage = "Card processed. Press Enter to finish turn.";
}

void Game::applySurpriseCard() {
    Player& p = players[currentPlayerIndex];
    int choice = drawSurpriseCard();

    switch (choice) {
        case 0:
            p.receive(100);
            lastAction += " Surprise: Tech innovation award! Collected $100.";
            stage = TurnStage::TURN_FINISHED;
            promptMessage = "Press Enter to finish turn.";
            break;
        case 1:
            if (p.canAfford(50)) {
                p.pay(50);
                lastAction += " Surprise: Speeding ticket penalty. Paid $50 to bank.";
                stage = TurnStage::TURN_FINISHED;
                promptMessage = "Press Enter to finish turn.";
            } else {
                lastAction += " Surprise: Cannot afford $50 fine and went bankrupt!";
                declareBankruptcy(currentPlayerIndex);
            }
            break;
        case 2:
            if (p.canAfford(100)) {
                p.pay(100);
                lastAction += " Surprise: Luxury hotel inspection fee. Paid $100.";
                stage = TurnStage::TURN_FINISHED;
                promptMessage = "Press Enter to finish turn.";
            } else {
                lastAction += " Surprise: Cannot afford $100 fee and went bankrupt!";
                declareBankruptcy(currentPlayerIndex);
            }
            break;
        case 3:
            p.receive(50);
            lastAction += " Surprise: Airline travel voucher refund! Collected $50.";
            stage = TurnStage::TURN_FINISHED;
            promptMessage = "Press Enter to finish turn.";
            break;
        case 4: {
            int oldPos = p.getPosition();
            int newPos = (oldPos + 3) % 40;
            std::string startBonus = "";
            if (oldPos + 3 >= 40) {
                p.receive(200);
                startBonus = " (Passed Start: +$200)";
            }
            p.moveTo(newPos);
            lastAction += " Surprise: Fast transit! Advanced 3 spaces to "
                         + board.getTile(newPos).getFullName() + "." + startBonus;
            resolveTileLanding(newPos, false);
            break;
        }
        case 5:
            p.moveTo(10);
            p.setInPrison(true);
            lastAction += " Surprise: Customs violation! Sent directly to Prison!";
            stage = TurnStage::TURN_FINISHED;
            promptMessage = "Sent to prison! Press Enter to finish turn.";
            break;
    }
}

bool Game::isCurrentTilePurchasableAndAvailable() const {
    const Player& p = players[currentPlayerIndex];
    const Tile& t = board.getTile(p.getPosition());
    if (t.isPurchasable()) {
        const Property* prop = t.getProperty();
        return prop && !prop->isOwned();
    }
    return false;
}

bool Game::canAffordCurrentTile() const {
    const Player& p = players[currentPlayerIndex];
    const Tile& t = board.getTile(p.getPosition());
    if (t.isPurchasable()) {
        const Property* prop = t.getProperty();
        return prop && p.canAfford(prop->getPurchasePrice());
    }
    return false;
}

bool Game::buyCurrentTile() {
    Player& p = players[currentPlayerIndex];
    Tile& t = board.getTile(p.getPosition());
    if (t.isPurchasable()) {
        Property* prop = t.getProperty();
        if (prop && !prop->isOwned() && p.canAfford(prop->getPurchasePrice())) {
            p.pay(prop->getPurchasePrice());
            prop->setOwnerIndex(currentPlayerIndex);
            lastAction = p.getName() + " purchased " + prop->getName()
                         + " for $" + std::to_string(prop->getPurchasePrice()) + ".";
            stage = TurnStage::TURN_FINISHED;
            promptMessage = "Property bought! Press Enter to finish turn.";
            updateBoardDisplay();
            return true;
        }
    }
    stage = TurnStage::TURN_FINISHED;
    promptMessage = "Could not purchase property. Press Enter to finish turn.";
    updateBoardDisplay();
    return false;
}

void Game::skipCurrentTilePurchase() {
    Player& p = players[currentPlayerIndex];
    const Tile& t = board.getTile(p.getPosition());
    lastAction = p.getName() + " decided not to buy " + t.getFullName() + ".";
    stage = TurnStage::TURN_FINISHED;
    promptMessage = "Skipped purchase. Press Enter to finish turn.";
    updateBoardDisplay();
}

void Game::declareBankruptcy(int playerIndex) {
    if (playerIndex < 0 || playerIndex >= playerCount) {
        throw std::out_of_range("Player index out of range in declareBankruptcy.");
    }
    Player& p = players[playerIndex];
    p.setInactive();
    board.clearPlayerProperties(playerIndex);
    stage = TurnStage::TURN_FINISHED;
    promptMessage = p.getName() + " is bankrupt and eliminated! Press Enter to proceed.";
    checkGameEndConditions();
    updateBoardDisplay();
}

void Game::checkGameEndConditions() {
    int activeCount = 0;
    int lastActiveIdx = -1;
    for (int i = 0; i < playerCount; ++i) {
        if (players[i].isActive()) {
            activeCount++;
            lastActiveIdx = i;
        }
    }

    if (activeCount <= 1) {
        gameOver = true;
        stage = TurnStage::GAME_OVER;
        if (activeCount == 1) {
            winnerAnnouncement = "Game Over! " + players[lastActiveIdx].getName()
                                 + " is the last standing player and wins the game!";
        } else {
            winnerAnnouncement = "Game Over! All players were eliminated.";
        }
        promptMessage = winnerAnnouncement;
        return;
    }

    if (totalIndividualTurns >= maxIndividualTurns) {
        gameOver = true;
        stage = TurnStage::GAME_OVER;
        int maxCash = -1;
        std::vector<int> topPlayers;
        for (int i = 0; i < playerCount; ++i) {
            if (players[i].isActive()) {
                if (players[i].getCash() > maxCash) {
                    maxCash = players[i].getCash();
                    topPlayers.clear();
                    topPlayers.push_back(i);
                } else if (players[i].getCash() == maxCash) {
                    topPlayers.push_back(i);
                }
            }
        }
        if (topPlayers.size() == 1) {
            winnerAnnouncement = "Turn limit reached (" + std::to_string(maxIndividualTurns)
                                 + " turns)! Winner by highest cash balance: "
                                 + players[topPlayers[0]].getName() + " with $"
                                 + std::to_string(maxCash) + "!";
        } else {
            winnerAnnouncement = "Turn limit reached (" + std::to_string(maxIndividualTurns)
                                 + " turns)! It's a tie between top players with $"
                                 + std::to_string(maxCash) + "!";
        }
        promptMessage = winnerAnnouncement;
    }
}

void Game::endTurn() {
    if (gameOver) return;

    totalIndividualTurns++;
    checkGameEndConditions();
    if (gameOver) {
        updateBoardDisplay();
        return;
    }

    // Advance to next active player
    int attempts = 0;
    do {
        currentPlayerIndex = (currentPlayerIndex + 1) % playerCount;
        if (currentPlayerIndex == 0) {
            currentTurn++;
        }
        attempts++;
    } while (!players[currentPlayerIndex].isActive() && attempts <= playerCount * 2);

    Player& nextPlayer = players[currentPlayerIndex];

    // Check jail condition for next player
    if (nextPlayer.isInPrison()) {
        if (nextPlayer.getPrisonTurnsSkipped() >= 2) {
            nextPlayer.resetPrisonStatus();
            lastAction = nextPlayer.getName() + " completed 2 skipped turns in jail and is released for free!";
            stage = TurnStage::AWAITING_ROLL;
            promptMessage = nextPlayer.getName() + " is free. Press Enter to roll dice.";
        } else {
            stage = TurnStage::JAIL_CHOICE;
            promptMessage = nextPlayer.getName() + " is in Prison. Enter 1 to pay $50 fine or 2 to skip turn: ";
        }
    } else {
        stage = TurnStage::AWAITING_ROLL;
        promptMessage = nextPlayer.getName() + "'s turn. Press Enter to roll the dice.";
    }

    updateBoardDisplay();
}

std::vector<int> Game::getOwnedPropertyPositions(int playerIndex) const {
    std::vector<int> owned;
    if (playerIndex < 0 || playerIndex >= playerCount) {
        return owned;
    }
    for (int pos = 0; pos < 40; ++pos) {
        const Property* prop = board.getPropertyAt(pos);
        if (prop && prop->getOwnerIndex() == playerIndex) {
            owned.push_back(pos);
        }
    }
    return owned;
}

bool Game::validateTrade(const TradeOffer& offer) const {
    int pIdx = offer.getProposerIndex();
    int rIdx = offer.getReceiverIndex();

    if (pIdx < 0 || pIdx >= playerCount || rIdx < 0 || rIdx >= playerCount) {
        return false;
    }
    if (pIdx == rIdx) {
        return false;
    }
    if (!players[pIdx].isActive() || !players[rIdx].isActive()) {
        return false;
    }

    int offeredCash = offer.getOfferedCash();
    int requestedCash = offer.getRequestedCash();
    if (offeredCash < 0 || requestedCash < 0) {
        return false;
    }
    if (!players[pIdx].canAfford(offeredCash) || !players[rIdx].canAfford(requestedCash)) {
        return false;
    }

    const std::vector<int>& offeredProps = offer.getOfferedPropertyPositions();
    const std::vector<int>& requestedProps = offer.getRequestedPropertyPositions();
    if (offeredProps.empty() && requestedProps.empty()) {
        return false;
    }

    for (size_t i = 0; i < offeredProps.size(); ++i) {
        int pos = offeredProps[i];
        if (pos < 0 || pos >= 40) return false;
        const Property* prop = board.getPropertyAt(pos);
        if (!prop || prop->getOwnerIndex() != pIdx) return false;
        for (size_t j = i + 1; j < offeredProps.size(); ++j) {
            if (offeredProps[j] == pos) return false;
        }
    }

    for (size_t i = 0; i < requestedProps.size(); ++i) {
        int pos = requestedProps[i];
        if (pos < 0 || pos >= 40) return false;
        const Property* prop = board.getPropertyAt(pos);
        if (!prop || prop->getOwnerIndex() != rIdx) return false;
        for (size_t j = i + 1; j < requestedProps.size(); ++j) {
            if (requestedProps[j] == pos) return false;
        }
    }

    return true;
}

bool Game::executeTrade(const TradeOffer& offer) {
    if (!validateTrade(offer)) {
        return false;
    }

    int pIdx = offer.getProposerIndex();
    int rIdx = offer.getReceiverIndex();
    int offeredCash = offer.getOfferedCash();
    int requestedCash = offer.getRequestedCash();
    const std::vector<int>& offeredProps = offer.getOfferedPropertyPositions();
    const std::vector<int>& requestedProps = offer.getRequestedPropertyPositions();

    if (offeredCash > 0) {
        players[pIdx].pay(offeredCash);
        players[rIdx].receive(offeredCash);
    }
    if (requestedCash > 0) {
        players[rIdx].pay(requestedCash);
        players[pIdx].receive(requestedCash);
    }

    for (int pos : offeredProps) {
        Property* prop = board.getPropertyAt(pos);
        if (prop) {
            prop->setOwnerIndex(rIdx);
        }
    }
    for (int pos : requestedProps) {
        Property* prop = board.getPropertyAt(pos);
        if (prop) {
            prop->setOwnerIndex(pIdx);
        }
    }

    lastAction = players[pIdx].getName() + " completed a trade with " + players[rIdx].getName() + ".";
    updateBoardDisplay();
    return true;
}

void Game::awardCash(int playerIndex, int amount) {
    if (playerIndex >= 0 && playerIndex < playerCount) {
        players[playerIndex] += amount;
        updateBoardDisplay();
    }
}

void Game::deductCash(int playerIndex, int amount) {
    if (playerIndex >= 0 && playerIndex < playerCount) {
        players[playerIndex] -= amount;
        updateBoardDisplay();
    }
}
