#include "CLIController.h"
#include "Color.h"
#include <algorithm>
#include <iostream>
#include <limits>
#include <sstream>
#include <stdexcept>
#include <cassert>

#ifdef _WIN32
#include <windows.h>
#ifndef ENABLE_VIRTUAL_TERMINAL_PROCESSING
#define ENABLE_VIRTUAL_TERMINAL_PROCESSING 0x0004
#endif
static void enableVirtualTerminal() {
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    if (hOut != INVALID_HANDLE_VALUE) {
        DWORD dwMode = 0;
        if (GetConsoleMode(hOut, &dwMode)) {
            dwMode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
            SetConsoleMode(hOut, dwMode);
        }
    }
}
#endif

CLIController::CLIController() {
#ifdef _WIN32
    enableVirtualTerminal();
    SetConsoleOutputCP(CP_UTF8);
#endif
}

void CLIController::waitForEnter(const std::string& message) const {
    std::cout << message << std::flush;
    if (std::cin.eof()) return;
    std::string line;
    std::getline(std::cin, line);
}

int CLIController::getValidatedInt(int minVal, int maxVal, const std::string& prompt) {
    int choice = 0;
    while (true) {
        if (std::cin.eof()) {
            return maxVal;
        }
        std::cout << prompt;
        if (std::cin >> choice) {
            if (choice >= minVal && choice <= maxVal) {
                // Clear any remaining characters in current line
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                return choice;
            } else {
                std::cout << "Invalid selection! Please enter a number between "
                          << minVal << " and " << maxVal << ".\n";
            }
        } else {
            if (std::cin.eof()) {
                return maxVal;
            }
            std::cout << "Invalid input! Please enter a valid number.\n";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
    }
}

void CLIController::displayMainMenu() const {
    std::cout << "\n========================================\n"
              << "        MONOPOLY: GLOBAL EDITION        \n"
              << "========================================\n"
              << "1. Start New Game\n"
              << "2. View Rules\n"
              << "3. View OOP Concepts\n"
              << "4. Run OOP & Operator Tests\n"
              << "5. Exit\n";
}

void CLIController::showRules() const {
    std::cout << "\n====================================================================================\n"
              << "                             GAMEPLAY RULES SUMMARY                                 \n"
              << "====================================================================================\n"
              << "1. PLAYERS & STARTING CASH:\n"
              << "   - 2 to 4 human players start with $1,500 cash on position 0 (Start).\n"
              << "\n2. MOVEMENT & START BONUS:\n"
              << "   - On each turn, two 6-sided dice are rolled.\n"
              << "   - Collect $200 whenever you pass or land on Start in normal movement.\n"
              << "   - Direct movement to Prison never grants the Start bonus.\n"
              << "\n3. PURCHASING & OWNERSHIP:\n"
              << "   - Unowned properties can be bought for their printed price.\n"
              << "   - If you choose to skip or cannot afford it, ownership remains unowned.\n"
              << "\n4. RENT RULES:\n"
              << "   - City: 20% of purchase price (base rent).\n"
              << "   - Airport: Rent increases with owned airports: 1=$25, 2=$50, 3=$100, 4=$200.\n"
              << "   - Utility: 4x dice roll if 1 utility owned; 10x dice roll if both are owned.\n"
              << "\n5. TRADING:\n"
              << "   - Before rolling, an active player may propose at most one trade per turn.\n"
              << "   - Players can trade properties, cash, or combinations if both accept.\n"
              << "\n6. SPECIAL SPACES & CARDS:\n"
              << "   - Earnings Tax: Pay 10% of current cash balance.\n"
              << "   - Premium Tax: Flat fee of $75.\n"
              << "   - Treasure: Pure reward cards ($50, $100, $150, $200, group gifts, rebates).\n"
              << "   - Surprise: Dynamic cards with rewards, penalties, fast forward, or prison.\n"
              << "   - Vacation: Safe haven tile with no action or monetary effect.\n"
              << "\n7. PRISON RULES:\n"
              << "   - Landing on position 10 normally is 'Just Visiting'.\n"
              << "   - Sent to prison from tile 30 (Go To Prison) or card.\n"
              << "   - On jailed turns: pay $50 fine to exit, or skip turn. Released after 2 skips.\n"
              << "\n8. BANKRUPTCY & WINNING:\n"
              << "   - If a player cannot afford rent or taxes, they go bankrupt and are eliminated.\n"
              << "   - Bankrupt player's properties return to the bank.\n"
              << "   - The last active player wins! (Safety limit: 100 turns; highest cash wins).\n"
              << "====================================================================================\n";
    waitForEnter();
}

void CLIController::showOOPConcepts() const {
    std::cout << "\n====================================================================================\n"
              << "                      C++ OOP CONCEPTS DEMONSTRATED                                 \n"
              << "====================================================================================\n"
              << "1. CLASSES & OBJECTS:\n"
              << "   - Modular classes: Player, Board, Dice, Tile, Game, CLIController.\n"
              << "   - 28 individual, named classes for purchasable properties (22 Cities, 4 Airports,\n"
              << "     2 Utilities), each with its own constructor and tailored parameters.\n"
              << "\n2. ENCAPSULATION & DATA HIDING:\n"
              << "   - Private data members across all classes (cash, position, owners, dice state).\n"
              << "   - Public getters, setters, and guarded state transitions preventing invalid states.\n"
              << "\n3. INHERITANCE & ABSTRACT BASE CLASS:\n"
              << "   - Abstract base class 'Property' defines common data and pure virtual calculateRent().\n"
              << "   - Category classes 'CityProperty', 'AirportProperty', and 'UtilityProperty'\n"
              << "     inherit from Property and override calculateRent() with their own rules.\n"
              << "   - All 28 named properties inherit from their respective category class.\n"
              << "\n4. RUNTIME POLYMORPHISM:\n"
              << "   - Tiles and Game interact with properties through base-class 'Property*' pointers.\n"
              << "   - Calling prop->calculateRent(...) dispatches dynamically to the derived class.\n"
              << "\n5. CONSTRUCTOR CHAINING & COMPOSITION:\n"
              << "   - Derived classes chain constructors up to Property; Board composes 28 properties & 40 Tiles.\n"
              << "\n6. OPERATOR OVERLOADING:\n"
              << "   - Score & balance copy arithmetic: Player operator+(int), Player operator-(int).\n"
              << "   - Compound assignment: Player& operator+=(int), Player& operator-=(int).\n"
              << "   - Comparison operators: operator>, operator<, operator== (comparing cash balances).\n"
              << "   - Stream insertion: friend ostream& operator<<(ostream&, const Player&).\n"
              << "   - Stream extraction: friend istream& operator>>(istream&, Player&) (reads name safely).\n"
              << "   - Board renderer stream operator: friend ostream& operator<<(ostream&, const Board&)\n"
              << "     called via 'cout << board' to render the complete 111-column perimeter grid.\n"
              << "====================================================================================\n";
    waitForEnter();
}

void CLIController::runOOPTests() {
    std::cout << "\n====================================================================================\n"
              << "                      RUNNING AUTOMATED OOP & OPERATOR TESTS                        \n"
              << "====================================================================================\n";

    // Test 1: Player copy arithmetic operators
    std::cout << "[Test 1] Testing Player copy operators + and - ...\n";
    Player p1("Alice", 1500);
    Player pPlus = p1 + 500;
    Player pMinus = p1 - 300;

    std::cout << "  Original: " << p1 << " (should remain $1500)\n";
    std::cout << "  p1 + 500: " << pPlus << " (should be $2000)\n";
    std::cout << "  p1 - 300: " << pMinus << " (should be $1200)\n";
    assert(p1.getCash() == 1500 && "Original p1 must not mutate!");
    assert(pPlus.getCash() == 2000 && "Copy must have $2000!");
    assert(pMinus.getCash() == 1200 && "Copy must have $1200!");
    std::cout << "  >> PASS: Copy operators create modified copies without mutating the original object.\n\n";

    // Test 2: Compound assignment operators
    std::cout << "[Test 2] Testing Player compound assignment operators += and -= ...\n";
    Player p2("Bob", 1000);
    p2 += 250;
    assert(p2.getCash() == 1250 && "+= failed!");
    p2 -= 500;
    assert(p2.getCash() == 750 && "-= failed!");
    std::cout << "  After += 250 and -= 500: " << p2 << "\n";
    std::cout << "  >> PASS: Compound operators properly mutate the target player object.\n\n";

    // Test 3: Comparison operators
    std::cout << "[Test 3] Testing Comparison operators >, <, == ...\n";
    Player pa("PlayerA", 1800);
    Player pb("PlayerB", 1200);
    Player pc("PlayerC", 1800);
    assert(pa > pb);
    assert(pb < pa);
    assert(pa == pc);
    std::cout << "  pa ($1800) > pb ($1200): " << (pa > pb ? "true" : "false") << "\n";
    std::cout << "  pb ($1200) < pa ($1800): " << (pb < pa ? "true" : "false") << "\n";
    std::cout << "  pa ($1800) == pc ($1800): " << (pa == pc ? "true" : "false") << "\n";
    std::cout << "  >> PASS: Comparison operators correctly evaluate player cash balances.\n\n";

    // Test 4: Stream extraction >> and insertion <<
    std::cout << "[Test 4] Testing Stream Extraction operator>> and Insertion operator<< ...\n";
    Player pStream;
    std::istringstream iss("Uvan Rishee");
    iss >> pStream;
    assert(pStream.getName() == "Uvan Rishee");
    assert(pStream.getCash() == 1500);
    std::cout << "  Extracted Player via stream: " << pStream << "\n";
    std::cout << "  >> PASS: Stream extraction reads name while preserving valid initial game state.\n\n";

    // Test 5: 28 Named Property Classes inheritance & encapsulation
    std::cout << "[Test 5] Testing Named Property classes inheritance & ownership ...\n";
    Salvador salvador;
    NewYork newyork;
    TLVAirport tlvAirport;
    PowerCompany powerCompany;

    assert(salvador.getName() == "Salvador" && salvador.getPrice() == 60 && salvador.getBaseRent() == 12);
    assert(newyork.getName() == "New York" && newyork.getPrice() == 400 && newyork.getBaseRent() == 80);
    assert(tlvAirport.getName() == "TLV Airport" && tlvAirport.getPrice() == 200);
    assert(powerCompany.getName() == "Power Company" && powerCompany.getPrice() == 150);

    // Test ownership transitions
    assert(!salvador.isOwned());
    salvador.setOwnerIndex(1);
    assert(salvador.isOwned() && salvador.getOwnerIndex() == 1);
    salvador.clearOwner();
    assert(!salvador.isOwned());
    std::cout << "  >> PASS: Named property classes inherit from Property and manage ownership cleanly.\n\n";

    // Test 6: Runtime Polymorphism & Rent Calculation rules
    std::cout << "[Test 6] Testing Runtime Polymorphism via Property* for City, Airport, Utility ...\n";
    MUCAirport mucAirport;
    Property* propPtr = nullptr;

    propPtr = &salvador;
    assert(propPtr->calculateRent(0, 0, 7) == 12); // 20% of 60

    propPtr = &mucAirport;
    assert(propPtr->calculateRent(1, 0, 7) == 25);
    assert(propPtr->calculateRent(2, 0, 7) == 50);
    assert(propPtr->calculateRent(3, 0, 7) == 100);
    assert(propPtr->calculateRent(4, 0, 7) == 200);

    propPtr = &powerCompany;
    assert(propPtr->calculateRent(0, 1, 8) == 32);  // 4 * 8
    assert(propPtr->calculateRent(0, 2, 8) == 80);  // 10 * 8
    std::cout << "  >> PASS: Property* dispatches calculateRent() polymorphically to City, Airport, and Utility.\n\n";

    // Test 7: Full 40-Tile Board rendering via cout << board
    std::cout << "[Test 7] Demonstrating Live Board Renderer via 'std::cout << board' ...\n";
    Board testBoard;
    Player testPlayers[3] = {
        Player("Uvan", 1600),
        Player("Tharun", 1400),
        Player("Kiran", 1500)
    };
    testPlayers[0].moveTo(1);  // Salvador
    testPlayers[1].moveTo(10); // Prison
    testPlayers[2].moveTo(25); // CDG Airport

    testBoard.getPropertyAt(1)->setOwnerIndex(0); // Owned by Uvan (O1)
    testBoard.getPropertyAt(25)->setOwnerIndex(1); // Owned by Tharun (O2)

    testBoard.setDisplayContext(testPlayers, 3, 5, 0, 3, 4,
                                "Automated test: Uvan rolled 3+4=7 and landed on Salvador.");

    std::cout << testBoard;
    std::cout << "\n>> PASS: All 40 tiles, player markers, ownership markers, and center status rendered!\n\n";

    // Test 8: Player-to-Player Trading Validation & Atomic Execution
    std::cout << "[Test 8] Testing Player-to-Player Trading (valid, rejected, and invalid cases) ...\n";
    Game tradeGame;
    tradeGame.setPlayerCount(3);
    tradeGame.setPlayerName(0, "Alice");
    tradeGame.setPlayerName(1, "Bob");
    tradeGame.setPlayerName(2, "Charlie");
    tradeGame.startNewGame();

    // Assign properties for trading tests
    const_cast<Board&>(tradeGame.getBoard()).getPropertyAt(1)->setOwnerIndex(0);  // Salvador -> Alice
    const_cast<Board&>(tradeGame.getBoard()).getPropertyAt(3)->setOwnerIndex(0);  // Rio -> Alice
    const_cast<Board&>(tradeGame.getBoard()).getPropertyAt(5)->setOwnerIndex(1);  // TLV Airport -> Bob
    const_cast<Board&>(tradeGame.getBoard()).getPropertyAt(6)->setOwnerIndex(1);  // Tel Aviv -> Bob

    // 8a. Property for property
    TradeOffer propForProp(0, 1, {1}, {5}, 0, 0);
    assert(tradeGame.executeTrade(propForProp));
    assert(tradeGame.getBoard().getPropertyAt(1)->getOwnerIndex() == 1);
    assert(tradeGame.getBoard().getPropertyAt(5)->getOwnerIndex() == 0);

    // 8b. Property for cash
    TradeOffer propForCash(0, 1, {5}, {}, 0, 200);
    assert(tradeGame.executeTrade(propForCash));
    assert(tradeGame.getBoard().getPropertyAt(5)->getOwnerIndex() == 1);
    assert(tradeGame.getPlayer(0).getCash() == 1700);
    assert(tradeGame.getPlayer(1).getCash() == 1300);

    // 8c. Property + cash for multiple properties
    TradeOffer comboTrade(0, 1, {3}, {1, 6}, 100, 0);
    assert(tradeGame.executeTrade(comboTrade));
    assert(tradeGame.getBoard().getPropertyAt(3)->getOwnerIndex() == 1);
    assert(tradeGame.getBoard().getPropertyAt(1)->getOwnerIndex() == 0);
    assert(tradeGame.getBoard().getPropertyAt(6)->getOwnerIndex() == 0);
    assert(tradeGame.getPlayer(0).getCash() == 1600);
    assert(tradeGame.getPlayer(1).getCash() == 1400);

    // Snapshot state to verify invalid trades leave state untouched
    int aliceCashBefore = tradeGame.getPlayer(0).getCash();
    int bobCashBefore = tradeGame.getPlayer(1).getCash();
    int owner1Before = tradeGame.getBoard().getPropertyAt(1)->getOwnerIndex();
    int owner3Before = tradeGame.getBoard().getPropertyAt(3)->getOwnerIndex();

    // Invalid ownership
    assert(!tradeGame.executeTrade(TradeOffer(0, 1, {3}, {}, 0, 100)));
    // Insufficient cash
    assert(!tradeGame.executeTrade(TradeOffer(0, 1, {1}, {}, 0, 5000)));
    // Negative cash
    assert(!tradeGame.executeTrade(TradeOffer(0, 1, {1}, {}, -50, 0)));
    // Duplicate property
    assert(!tradeGame.executeTrade(TradeOffer(0, 1, {1, 1}, {3}, 0, 0)));
    // Self-trade
    assert(!tradeGame.executeTrade(TradeOffer(0, 0, {1}, {6}, 0, 0)));
    // Empty trade
    assert(!tradeGame.executeTrade(TradeOffer(0, 1, {}, {}, 0, 0)));
    // Cash-only trade (no properties involved)
    assert(!tradeGame.executeTrade(TradeOffer(0, 1, {}, {}, 100, 0)));
    assert(!tradeGame.executeTrade(TradeOffer(0, 1, {}, {}, 50, 100)));
    // Inactive player
    tradeGame.declareBankruptcy(2);
    assert(!tradeGame.executeTrade(TradeOffer(0, 2, {1}, {}, 0, 50)));

    assert(tradeGame.getPlayer(0).getCash() == aliceCashBefore);
    assert(tradeGame.getPlayer(1).getCash() == bobCashBefore);
    assert(tradeGame.getBoard().getPropertyAt(1)->getOwnerIndex() == owner1Before);
    assert(tradeGame.getBoard().getPropertyAt(3)->getOwnerIndex() == owner3Before);

    // Verify rent & airport/utility counts update dynamically after a trade
    const_cast<Board&>(tradeGame.getBoard()).getPropertyAt(15)->setOwnerIndex(0); // MUC Airport -> Alice
    const_cast<Board&>(tradeGame.getBoard()).getPropertyAt(25)->setOwnerIndex(0); // CDG Airport -> Alice
    assert(tradeGame.getBoard().getOwnedAirportsCount(0) == 2);
    assert(tradeGame.getBoard().getPropertyAt(15)->calculateRent(tradeGame.getBoard().getOwnedAirportsCount(0), 0, 7) == 50);

    // Alice trades MUC Airport (15) to Bob (1) for $100
    assert(tradeGame.executeTrade(TradeOffer(0, 1, {15}, {}, 0, 100)));
    assert(tradeGame.getBoard().getPropertyAt(15)->getOwnerIndex() == 1);
    assert(tradeGame.getBoard().getOwnedAirportsCount(0) == 1);
    assert(tradeGame.getBoard().getOwnedAirportsCount(1) == 2); // Bob already owns TLV (5)
    assert(tradeGame.getBoard().getPropertyAt(25)->calculateRent(tradeGame.getBoard().getOwnedAirportsCount(0), 0, 7) == 25);
    assert(tradeGame.getBoard().getPropertyAt(15)->calculateRent(tradeGame.getBoard().getOwnedAirportsCount(1), 0, 7) == 50);
    std::cout << "  >> PASS: All valid, invalid, and post-trade rent scenarios passed atomically!\n\n";

    // Test 9: Exception Handling (std::out_of_range & std::invalid_argument)
    std::cout << "[Test 9] Testing Exception Handling for invalid inputs and bounds ...\n";
    bool caughtNegativeCash = false;
    try {
        Player badPlayer("Bad", -100);
    } catch (const std::invalid_argument&) {
        caughtNegativeCash = true;
    }
    assert(caughtNegativeCash);

    bool caughtNegativeReceive = false;
    try {
        p1.receive(-50);
    } catch (const std::invalid_argument&) {
        caughtNegativeReceive = true;
    }
    assert(caughtNegativeReceive);

    bool caughtOutOfRangeMove = false;
    try {
        p1.moveTo(40);
    } catch (const std::out_of_range&) {
        caughtOutOfRangeMove = true;
    }
    assert(caughtOutOfRangeMove);

    bool caughtOutOfRangeTile = false;
    try {
        testBoard.getTile(-1);
    } catch (const std::out_of_range&) {
        caughtOutOfRangeTile = true;
    }
    assert(caughtOutOfRangeTile);

    bool caughtInvalidOwner = false;
    try {
        salvador.setOwnerIndex(5);
    } catch (const std::out_of_range&) {
        caughtInvalidOwner = true;
    }
    assert(caughtInvalidOwner);
    std::cout << "  >> PASS: All out-of-range and invalid-argument exceptions caught cleanly!\n";

    std::cout << "====================================================================================\n"
              << "                         ALL OOP & OPERATOR TESTS PASSED!                           \n"
              << "====================================================================================\n";
    waitForEnter();
}

void CLIController::startNewGameFlow() {
    int numPlayers = getValidatedInt(2, 4, "\nEnter number of players (2 to 4): ");
    game.setPlayerCount(numPlayers);

    std::cout << "\nEnter player names:\n";
    for (int i = 0; i < numPlayers; ++i) {
        std::cout << "Player " << (i + 1) << " name: ";
        Player tempPlayer;
        std::cin >> tempPlayer; // Directly demonstrates overloaded operator>>
        game.setPlayerName(i, tempPlayer.getName());
    }

    game.startNewGame();
    std::cout << game.getBoard();
    playTurnLoop();
}

std::vector<int> CLIController::selectPropertiesFromPlayer(int playerIndex, const std::string& label) {
    std::vector<int> selected;
    std::vector<int> owned = game.getOwnedPropertyPositions(playerIndex);

    if (owned.empty()) {
        std::cout << Color::DIM << "  " << label << " owns no properties." << Color::RESET << "\n";
        return selected;
    }

    std::cout << "\n  " << Color::BOLD << "Properties owned by "
              << Color::getPlayerColor(playerIndex) << label << Color::RESET << ":\n";
    for (size_t i = 0; i < owned.size(); ++i) {
        const Property* prop = game.getBoard().getPropertyAt(owned[i]);
        std::string tColor = Color::getTileColor(owned[i]);
        std::cout << "    " << (i + 1) << ". [" << owned[i] << "] "
                  << tColor << prop->getName() << Color::RESET
                  << " ($" << prop->getPurchasePrice() << ")\n";
    }

    while (true) {
        int pick = getValidatedInt(0, static_cast<int>(owned.size()),
                                   "  Select property number to add (0 when done): ");
        if (std::cin.eof() || pick == 0) {
            break;
        }
        int pos = owned[pick - 1];
        if (std::find(selected.begin(), selected.end(), pos) != selected.end()) {
            std::cout << Color::DIM << "  Property already selected." << Color::RESET << "\n";
        } else {
            selected.push_back(pos);
            std::cout << "  Added " << Color::getTileColor(pos)
                      << game.getBoard().getPropertyAt(pos)->getName() << Color::RESET << ".\n";
        }
    }
    return selected;
}

void CLIController::handleTradeFlow() {
    int proposerIdx = game.getCurrentPlayerIndex();
    const Player& proposer = game.getCurrentPlayer();

    std::vector<int> candidates;
    for (int i = 0; i < game.getPlayerCount(); ++i) {
        if (i != proposerIdx && game.getPlayer(i).isActive()) {
            candidates.push_back(i);
        }
    }

    if (candidates.empty()) {
        std::cout << Color::DIM << "\nNo other active players available to trade with." << Color::RESET << "\n";
        return;
    }

    std::cout << "\n" << Color::BOLD << "--- PROPOSE TRADE ---" << Color::RESET << "\n";
    std::cout << "Select a player to trade with (0 to cancel):\n";
    for (size_t i = 0; i < candidates.size(); ++i) {
        const Player& cand = game.getPlayer(candidates[i]);
        std::cout << "  " << (i + 1) << ". " << Color::getPlayerColor(candidates[i])
                  << "P" << (candidates[i] + 1) << " - " << cand.getName() << Color::RESET
                  << " ($" << cand.getCash() << ")\n";
    }

    int targetChoice = getValidatedInt(0, static_cast<int>(candidates.size()), "Choice: ");
    if (std::cin.eof() || targetChoice == 0) {
        std::cout << Color::DIM << "Trade cancelled." << Color::RESET << "\n";
        return;
    }

    int receiverIdx = candidates[targetChoice - 1];
    const Player& receiver = game.getPlayer(receiverIdx);

    std::vector<int> offeredProps = selectPropertiesFromPlayer(proposerIdx, proposer.getName());
    int offeredCash = getValidatedInt(0, proposer.getCash(),
                                      "  Cash to offer (0 - $" + std::to_string(proposer.getCash()) + "): ");

    std::vector<int> requestedProps = selectPropertiesFromPlayer(receiverIdx, receiver.getName());
    int requestedCash = getValidatedInt(0, receiver.getCash(),
                                        "  Cash to request (0 - $" + std::to_string(receiver.getCash()) + "): ");

    TradeOffer offer(proposerIdx, receiverIdx, offeredProps, requestedProps, offeredCash, requestedCash);
    if (!game.validateTrade(offer)) {
        std::cout << "\033[1;33m\nInvalid trade offer (at least one property must be included). Trade cancelled (no state changed).\033[0m\n";
        return;
    }

    std::cout << "\n" << Color::BOLD << "--- TRADE OFFER SUMMARY ---" << Color::RESET << "\n";
    std::cout << Color::getPlayerColor(proposerIdx) << proposer.getName() << Color::RESET
              << " offers: " << Color::BOLD << "$" << offeredCash << Color::RESET;
    if (!offeredProps.empty()) {
        std::cout << " + Properties:";
        for (int pos : offeredProps) {
            std::cout << " [" << Color::getTileColor(pos)
                      << game.getBoard().getPropertyAt(pos)->getName() << Color::RESET << "]";
        }
    }
    std::cout << "\n" << Color::getPlayerColor(proposerIdx) << proposer.getName() << Color::RESET
              << " requests: " << Color::BOLD << "$" << requestedCash << Color::RESET;
    if (!requestedProps.empty()) {
        std::cout << " + Properties:";
        for (int pos : requestedProps) {
            std::cout << " [" << Color::getTileColor(pos)
                      << game.getBoard().getPropertyAt(pos)->getName() << Color::RESET << "]";
        }
    }
    std::cout << "\n" << Color::DIM << "---------------------------" << Color::RESET << "\n";
    std::cout << Color::getPlayerColor(receiverIdx) << receiver.getName() << Color::RESET
              << ", do you accept this trade?\n"
              << "1. Accept\n2. Reject\n";
    int decision = getValidatedInt(1, 2, "Choose option (1 or 2): ");

    if (decision == 1) {
        if (game.executeTrade(offer)) {
            std::cout << "\033[1;32m\nTrade accepted and executed!\033[0m\n";
            std::cout << game.getBoard();
        } else {
            std::cout << "\033[1;31m\nTrade validation failed. No changes were made.\033[0m\n";
        }
    } else {
        std::cout << "\033[1;33m\nTrade rejected. Game state remains unchanged.\033[0m\n";
    }
}

void CLIController::playTurnLoop() {
    while (!game.isGameOver()) {
        if (std::cin.eof()) {
            break;
        }

        TurnStage stage = game.getStage();
        if (stage == TurnStage::JAIL_CHOICE) {
            std::cout << "\n" << game.getCurrentPlayer().getName() << " is in Prison.\n";
            std::cout << "1. Pay $50 fine and roll\n";
            std::cout << "2. Skip turn (stay in prison)\n";
            int choice = getValidatedInt(1, 2, "Choose option (1 or 2): ");
            bool released = game.processJailChoice(choice == 1);
            if (!released) {
                std::cout << game.getBoard();
                waitForEnter("\n>> Press Enter to proceed to next turn...");
                game.endTurn();
                continue;
            }
        }

        // Minimal pre-roll option: Roll Dice or Propose Trade (at most once per turn)
        std::cout << "\n>> " << game.getCurrentPlayer().getName() << "'s turn.\n";
        std::cout << "1. Roll Dice\n";
        std::cout << "2. Propose Trade\n";
        int preChoice = getValidatedInt(1, 2, "Choose option (1 or 2): ");
        if (std::cin.eof()) break;

        if (preChoice == 2) {
            handleTradeFlow();
            if (std::cin.eof()) break;
            waitForEnter("\n>> Now press Enter to roll dice...");
            if (std::cin.eof()) break;
        }

        game.rollAndMove();
        std::cout << "\n" << game.getLastAction() << "\n";

        if (game.getStage() == TurnStage::BUY_DECISION) {
            std::cout << "\n" << game.getPromptMessage() << "\n";
            std::cout << "1. Buy Property\n";
            std::cout << "2. Skip Purchase\n";
            int choice = getValidatedInt(1, 2, "Choose option (1 or 2): ");
            if (choice == 1) {
                game.buyCurrentTile();
            } else {
                game.skipCurrentTilePurchase();
            }
        }

        // Print board ONCE after roll, move, and action updates
        std::cout << game.getBoard();

        if (game.isGameOver()) {
            break;
        }

        waitForEnter("\n>> Press Enter to proceed to next turn...");
        if (std::cin.eof()) break;

        game.endTurn();
    }

    if (std::cin.eof()) return;

    // Final game over summary
    std::cout << "\n============================================================\n"
              << "                        GAME OVER                           \n"
              << "============================================================\n"
              << game.getWinnerAnnouncement() << "\n"
              << "============================================================\n";
    waitForEnter("Press Enter to return to main menu...");
}

void CLIController::run() {
    bool running = true;
    while (running) {
        displayMainMenu();
        int choice = getValidatedInt(1, 5, "Enter choice (1-5): ");
        if (std::cin.eof()) {
            break;
        }
        try {
            switch (choice) {
                case 1:
                    startNewGameFlow();
                    break;
                case 2:
                    showRules();
                    break;
                case 3:
                    showOOPConcepts();
                    break;
                case 4:
                    runOOPTests();
                    break;
                case 5:
                    std::cout << "\nThank you for playing Monopoly: Global Edition! Goodbye.\n";
                    running = false;
                    break;
            }
        } catch (const std::exception& e) {
            std::cerr << "\n[Error] " << e.what() << "\nReturning to main menu...\n";
            waitForEnter();
        }
    }
}
