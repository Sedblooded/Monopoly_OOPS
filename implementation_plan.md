# Implementation Plan & Progress — Monopoly: Global Edition (End-Sem)

## Project Overview
Monopoly: Global Edition is a terminal-based, 40-space board game in C++17 upgraded for the end-semester OOP submission:
- **Inheritance & Runtime Polymorphism**: Abstract `Property` base class, `CityProperty`/`AirportProperty`/`UtilityProperty` category classes, and 28 named property subclasses.
- **Player-to-Player Trading**: Atomic `TradeOffer` validation and execution for properties and cash.
- **Support for 2–4 players** with $1,500 starting cash and two 6-sided dice.
- **Complete 40-tile rectangular perimeter board renderer** (`cout << board`) with fixed 111-column alignment, cell markers (`O-`/`O1`, `P-`/`P12`), and a dynamic central status panel.
- **Separation of concerns**: `include/` headers, `src/` definitions, and lean `main.cpp`.
- **Integrated OOP, Polymorphism & Trading Test Suite** accessible from the CLI menu for direct viva grading.

---

## Architecture & Layout Plan

```
Monopoly_Global_OOP_Antigravity_Bundle_Updated/
├── include/
│   ├── PropertyData.h
│   ├── properties/
│   │   ├── CityProperties.h
│   │   ├── AirportProperties.h
│   │   └── UtilityProperties.h
│   ├── Tile.h
│   ├── Player.h
│   ├── Dice.h
│   ├── Board.h
│   ├── Game.h
│   └── CLIController.h
├── src/
│   ├── PropertyData.cpp
│   ├── properties/
│   │   ├── CityProperties.cpp
│   │   ├── AirportProperties.cpp
│   │   └── UtilityProperties.cpp
│   ├── Player.cpp
│   ├── Dice.cpp
│   ├── Board.cpp
│   ├── Game.cpp
│   └── CLIController.cpp
├── main.cpp
├── README.md
└── implementation_plan.md
```

---

## Milestones & Actual Progress

### Milestone 1: Environment & Project Skeleton [Status: COMPLETED]
- [x] Create directory structure (`include/`, `include/properties/`, `src/`, `src/properties/`).
- [x] Implement `main.cpp` and minimal `CLIController`.
- [x] Verify C++17 compilation with GCC:
  `g++ -std=c++17 -Wall -Wextra -pedantic -Iinclude main.cpp src/*.cpp src/properties/*.cpp -o monopoly_global`

### Milestone 2: Player Class & Operator Overloading [Status: COMPLETED]
- [x] Declare and implement `Player` with private cash ($1,500), position (0), active flag, prison status, skipped turns counter.
- [x] Implement operators:
  - Copy arithmetic: `operator+(int)` and `operator-(int)`
  - Compound assignment: `operator+=(int)` and `operator-=(int)`
  - Comparisons: `operator>`, `operator<`, `operator==`
  - Stream operators: `operator<<` (format summary) and `operator>>` (read name only)
- [x] Test cases verifying copy preservation vs mutating assignments passed.

### Milestone 3: 28 Purchasable Property Classes via Composition [Status: COMPLETED]
- [x] Implement `PropertyData` helper (name, position, price, base rent, owner index, category, rent calculator).
- [x] Implement 22 City classes: `Salvador`, `Rio`, `TelAviv`, `Haifa`, `Jerusalem`, `Venice`, `Milan`, `Rome`, `Frankfurt`, `Munich`, `Berlin`, `Shenzhen`, `Beijing`, `Shanghai`, `Lyon`, `Toulouse`, `Paris`, `Liverpool`, `Manchester`, `London`, `SanFrancisco`, `NewYork`.
- [x] Implement 4 Airport classes: `TLVAirport`, `MUCAirport`, `CDGAirport`, `JKFAirport` ($200 each; rent $25, $50, $100, $200).
- [x] Implement 2 Utility classes: `PowerCompany`, `WaterCompany` ($150 each; rent 4x or 10x dice roll).
- [x] Tested property instantiation and ownership assignment/reset.

### Milestone 4: Terminal Board Layout & Core Renderer (`cout << board`) [Status: COMPLETED]
- [x] Construct 40 tiles with correct labels, abbreviations, prices, and positions.
- [x] Implement cell formatting helper:
  - Line 1: `[Index] [ShortName]` (e.g. `00 START `, `01 SALV. `)
  - Line 2: Price/Rent or Special (e.g. `B$60 R$12`, `TAX 10%  `)
  - Line 3: Owner & Occupant markers (e.g. `O1 P12  `, `O- P-   `)
- [x] Implement rectangular perimeter grid mapping:
  - Top row: 0 to 10
  - Right edge: 11 to 19
  - Bottom row: 30 down to 20 (left to right)
  - Left edge: 39 down to 31 (top to bottom)
- [x] Implement 89-column central status panel with live game data (turn, current player, cash, roll, last action, players legend).
- [x] Overload `friend std::ostream& operator<<(std::ostream& out, const Board& board)`.
- [x] Tested grid alignment in monochrome terminal across 2, 3, and 4 player configurations.

### Milestone 5: Dice & Gameplay Engine (`Dice`, `Game`) [Status: COMPLETED]
- [x] `Dice` class: two d6 dice with uniform random distribution seeded once (`std::mt19937`).
- [x] `Game` class:
  - Turn coordinator, 2–4 players.
  - Movement around 40 spaces with Start $200 reward (handles normal passing and exact landing; skips for Go To Prison).
  - Purchasing logic (Buy/Skip prompt; affordability check; single ownership enforcement).
  - Rent calculations: Cities (15% price), Airports ($25-$200), Utilities (4x/10x roll).
  - Special spaces:
    - Earnings Tax (10% cash) & Premium Tax ($75).
    - Jail (Just Visiting at 10 vs In Prison; $200 fine or 2-turn skip release).
    - Go To Prison (tile 30 -> direct to tile 10 without Start bonus).
    - Treasure and Surprise cards deck (rewards, penalties, movement).
    - Vacation (no effect).
  - Bankruptcy handling (insufficient funds -> assets return to bank, player marked inactive).
  - Win condition: 1 active player remaining or 100-turn cap tiebreak.

### Milestone 6: CLI Controller & Interactive Menus (`CLIController`) [Status: COMPLETED]
- [x] Main menu:
  1. Start New Game (2–4 players with full line names via `getline` / `operator>>`).
  2. View Rules (comprehensive breakdown matching spec).
  3. View OOP Concepts (honest explanation of classes, encapsulation, composition, operator overloading).
  4. Run OOP & Operator Tests (interactive automated test suite for grading/viva).
  5. Exit.
- [x] Input validation for choices, invalid characters, stream recovery (`cin.clear()`, ignore bad line, EOF handling).
- [x] Streamlined turn loop to render the board exactly ONCE after roll, movement, and actions are applied.
- [x] Implemented automatic word-wrapping for long action and prompt descriptions across central panel lines with proper continuation indentation.
- [x] Added player-specific ANSI color coding (P1 Cyan, P2 Yellow, P3 Green, P4 Magenta) for ownership markers, occupant numbers, and central panel roster.
- [x] Clean turn loop printing board, prompts, dice results, and action summaries.

### Milestone 7: Testing, Verification & README Documentation [Status: COMPLETED]
- [x] Ran automated test suite verifying all 12 board rendering criteria and all operator overloads (all tests passed).
- [x] Conducted multi-turn simulated game play-through with player movement, purchases, and turns.
- [x] Documented build and run commands in `README.md`.
- [x] Updated `implementation_plan.md` with final verification results.

---

### Milestone 8: End-Sem Inheritance & Runtime Polymorphism [Status: COMPLETED]
- [x] Replaced `PropertyData` composition with abstract `Property` base class (`virtual ~Property() = default`, pure virtual `calculateRent()` and `getBaseRent()`).
- [x] Added `CityProperty` (20% rent), `AirportProperty` ($25/$50/$100/$200), and `UtilityProperty` (4x/10x dice).
- [x] Converted all 28 named property classes to inherit from their respective category classes with constructor chaining.
- [x] Updated `Tile`, `Board`, and `Game::handleRent(Property*)` to dispatch `calculateRent()` polymorphically via `Property*`.

### Milestone 9: Rule Fixes & Bug Resolution [Status: COMPLETED]
- [x] Updated City rent from 15% to 20% (`price / 5`) across `CityProperty`, board tile labels, quick view, and rules text.
- [x] Updated Prison release fee from $200 to $50 across `Game`, `Board`, and `CLIController`.
- [x] Replaced static card indices with `std::vector<int>` + `std::shuffle` (`std::mt19937`) decks, reshuffling on exhaustion and resetting on `startNewGame()`.
- [x] Unified Surprise card movement destination handling via `Game::resolveTileLanding(pos, false)` without recursive card draws.
- [x] Cleared board property ownership on `startNewGame()`.

### Milestone 10: Player-to-Player Trading [Status: COMPLETED]
- [x] Added `TradeOffer` class (`include/TradeOffer.h`, `src/TradeOffer.cpp`).
- [x] Implemented `Game::validateTrade()` and atomic `Game::executeTrade()` supporting property-for-property, property-for-cash, multi-property, and combo trades.
- [x] Added minimal pre-roll CLI trade flow in `CLIController::handleTradeFlow()` (max 1 proposal per turn, skipped for jailed turns).
- [x] Added automated tests in `CLIController::runOOPTests()` covering polymorphism, 20% city rent, and valid/rejected/invalid trading cases.

---

## Verification Test Summary
- **Compilation**: `g++ -std=c++17 -Wall -Wextra -pedantic -Iinclude main.cpp src/*.cpp src/properties/*.cpp -o monopoly_global.exe` completed with exit code 0 and zero warnings.
- **Copy Operators Test**: `p1 + 500` and `p1 - 300` produced new objects ($2000 and $1200) while keeping `p1` unchanged at $1500.
- **Mutating Operators Test**: `p2 += 250` and `p2 -= 500` mutated `p2` balance as expected.
- **Relational Operators Test**: `<`, `>`, `==` accurately evaluated balances.
- **Stream Overloads**: `cin >> player` read multi-word names while keeping starting state; `cout << player` and `cout << board` formatted cleanly.
- **Live Board Layout**: 111-column perimeter rectangular grid rendered with top edge (0..10), right edge (11..19), bottom edge (30..20 left-to-right), left edge (39..31 top-to-bottom), and central 89-column status panel with dynamic markers.
