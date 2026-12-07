# Monopoly: Global Edition — C++ OOP End-Semester Project

A fully featured, terminal-based implementation of the custom 40-space **Monopoly: Global Edition** board game written in standard **C++17**.

Developed as an Object-Oriented Programming (OOP) project demonstrating:
- **Inheritance & Runtime Polymorphism**: Abstract `Property` base class with `CityProperty`, `AirportProperty`, and `UtilityProperty` derived classes overriding pure virtual `calculateRent()`.
- **28 Individual Named Property Classes** (22 Cities, 4 Airports, 2 Utilities) inheriting from their respective category classes.
- **Player-to-Player Trading**: Atomic `TradeOffer` validation and execution for properties, cash, and combinations.
- **Precision 40-Tile Rectangular Perimeter Board Renderer** with dynamic ASCII borders, player/owner markers, and central status panel invoked via `std::cout << board;`.
- **Comprehensive Operator Overloading**: Copy arithmetic (`+`, `-`), mutating assignment (`+=`, `-=`), comparisons (`>`, `<`, `==`), and stream I/O (`<<`, `>>`).
- **Interactive In-Game OOP Test Suite** accessible directly from the CLI menu for direct viva examination.

---

## 1. Build and Run Instructions

### Prerequisites
- Any standard **C++17** compiler (`g++`, `clang++`, or MSVC).

### Compile Command
Run the following standard command from the project root directory:

```bash
g++ -std=c++17 -Wall -Wextra -pedantic -Iinclude main.cpp src/*.cpp src/properties/*.cpp -o monopoly_global
```

### Running on Windows
```powershell
.\monopoly_global.exe
```

### Running on Linux / macOS
```bash
./monopoly_global
```

*Recommended terminal window size:* At least **115 columns by 35 rows** for full alignment.

---

## 2. Project File Organization

```
Monopoly_Global_EndSem/
├── include/
│   ├── Property.h                    # Abstract base class for all purchasable properties
│   ├── properties/
│   │   ├── CityProperties.h          # CityProperty + 22 named City classes
│   │   ├── AirportProperties.h       # AirportProperty + 4 named Airport classes
│   │   └── UtilityProperties.h       # UtilityProperty + 2 named Utility classes
│   ├── Tile.h                        # Board tile model referencing Property*
│   ├── Player.h                      # Player class with encapsulated state and operators
│   ├── Dice.h                        # Two d6 dice roller using mt19937 seeded once
│   ├── TradeOffer.h                  # Encapsulated player-to-player trade offer
│   ├── Board.h                       # Board perimeter layout, 28 property instances, and operator<<
│   ├── Game.h                        # Core gameplay coordinator, turns, rent, trading, cards
│   └── CLIController.h               # Terminal user interface, menus, trade prompts, and test runner
├── src/
│   ├── Property.cpp                  # Property base class constructor, getters, ownership
│   ├── properties/
│   │   ├── CityProperties.cpp        # CityProperty (20% rent) & 22 City constructors
│   │   ├── AirportProperties.cpp     # AirportProperty ($25-$200) & 4 Airport constructors
│   │   └── UtilityProperties.cpp     # UtilityProperty (4x/10x dice) & 2 Utility constructors
│   ├── Tile.cpp                      # Tile method implementations
│   ├── Player.cpp                    # Player methods and overloaded operators
│   ├── Dice.cpp                      # Dice generation logic
│   ├── TradeOffer.cpp                # TradeOffer constructor & getters
│   ├── Board.cpp                     # 40-tile rectangular layout & ASCII stream renderer
│   ├── Game.cpp                      # Rules engine, randomized decks, trading, jail, win checks
│   └── CLIController.cpp             # Menus, safe input extraction, trade flow, and test routines
├── main.cpp                          # Lean startup entry point calling CLIController::run()
├── implementation_plan.md            # Step-by-step progress, verification logs, and testing criteria
└── README.md                         # Project documentation and viva guide
```

---

## 3. Demonstration of Required OOP Concepts

### A. Encapsulation & Data Hiding
All mutable state (cash, position, active status, prison counters, owners) is held in `private` member variables across classes. Mutations occur only through validated public member functions (e.g., `canAfford(amount)`, `pay(amount)`, `receive(amount)`, `moveTo(pos)`).

### B. Inheritance, Abstract Classes & Runtime Polymorphism
Every one of the 28 purchasable spaces has its **own named class**:
- **22 Cities**: `Salvador`, `Rio`, `TelAviv`, `Haifa`, `Jerusalem`, `Venice`, `Milan`, `Rome`, `Frankfurt`, `Munich`, `Berlin`, `Shenzhen`, `Beijing`, `Shanghai`, `Lyon`, `Toulouse`, `Paris`, `Liverpool`, `Manchester`, `London`, `SanFrancisco`, `NewYork`.
- **4 Airports**: `TLVAirport`, `MUCAirport`, `CDGAirport`, `JKFAirport`.
- **2 Utilities**: `PowerCompany`, `WaterCompany`.

The property model uses a three-level inheritance hierarchy:
- **`Property`** (abstract base class): holds common encapsulated data (name, short name, board position, purchase price, owner index) and declares pure virtual `calculateRent(...)` and `getBaseRent()`, plus a virtual destructor.
- **`CityProperty`**, **`AirportProperty`**, and **`UtilityProperty`**: derive from `Property` and override `calculateRent()` with category-specific rules (City: 20% of price; Airport: $25/$50/$100/$200; Utility: 4x/10x dice total).
- **28 Named Property Classes**: derive from their respective category class and configure their values via constructor chaining.
- **Runtime Polymorphism**: `Tile` and `Game::handleRent(Property*)` hold and operate on base-class `Property*` pointers pointing to the live property objects owned by `Board`, dispatching `calculateRent()` dynamically at runtime.

### C. Player-to-Player Trading
Before rolling the dice on their turn, an active player may propose at most one trade to another active player via `CLIController::handleTradeFlow()`. The offer is encapsulated in `TradeOffer` and validated/executed atomically in `Game::validateTrade()` and `Game::executeTrade()`. Rejected or invalid trades leave all cash balances and property ownerships unchanged.

### C. Operator Overloading
The project implements and tests the following operators:
1. **Copy Score Arithmetic**:
   - `Player operator+(int amount) const`: Returns a new `Player` object with added cash without modifying the original.
   - `Player operator-(int amount) const`: Returns a new `Player` object with safely deducted cash (clamped at 0).
2. **Compound Assignment**:
   - `Player& operator+=(int amount)`: Adds funds directly to `*this`.
   - `Player& operator-=(int amount)`: Subtracts funds directly from `*this`.
3. **Relational Comparisons**:
   - `bool operator>(const Player& other) const`: Compares cash balance.
   - `bool operator<(const Player& other) const`: Compares cash balance.
   - `bool operator==(const Player& other) const`: Checks identical cash balance.
4. **Stream I/O Operators**:
   - `friend std::ostream& operator<<(std::ostream& out, const Player& player)`: Prints a formatted player summary.
   - `friend std::istream& operator>>(std::istream& in, Player& player)`: Safely extracts a player name via full-line input while preserving starting balance.
   - `friend std::ostream& operator<<(std::ostream& out, const Board& board)`: Renders the entire 40-tile rectangular board perimeter, player markers, ownership, and central panel.

---

## 4. 40-Tile Board Layout & Corner Orientation

The layout matches the provided Global Edition reference board:
- **Top-Left (00)**: `START` (Collect $200 passing/landing)
- **Top-Right (10)**: `PASSING BY / IN PRISON` (Just visiting unless sent to jail)
- **Bottom-Right (20)**: `VACATION` (Safe rest space, no fee)
- **Bottom-Left (30)**: `GO TO PRISON` (Direct jump to position 10, no Start bonus)

Perimeter ordering:
- **Top row (left to right)**: 0 (Start) → 1 to 9 → 10 (Prison)
- **Right edge (top to bottom)**: 11 (Venice) → 19 (Berlin)
- **Bottom row (left to right)**: 30 (Go to Prison) → 29 (Paris) down to 20 (Vacation)
- **Left edge (top to bottom)**: 39 (New York) down to 31 (Liverpool)

### Marker Notation & Player Color Coding:
Every player is assigned a dedicated ANSI color to easily differentiate tokens and ownership:
- **Player 1 (P1)**: **Bright Cyan** (`\033[1;36m`)
- **Player 2 (P2)**: **Bright Yellow** (`\033[1;33m`)
- **Player 3 (P3)**: **Bright Green** (`\033[1;32m`)
- **Player 4 (P4)**: **Bright Magenta** (`\033[1;35m`)

- **Ownership (`O-` / `O1`..`O4`)**: Indicates whether a property is unowned (`O-`) or owned by Player 1 through 4, displayed in the owner's assigned color.
- **Occupants (`P-` / `P1`..`P1234`)**: Indicates active occupants on the cell, with each player's number highlighted in their distinctive color.
- **Central Status Panel**: Highlights active player tokens in the player roster, current turn banner, and marker legend in their respective colors.
- **Precision Alignment**: All cell and panel borders compute visible character width (excluding ANSI escape sequences) so borders remain aligned in all terminals.

---

## 5. Summary of Implemented & Tested Features

| Feature Area | Status | Verification Details |
|---|---|---|
| **Compilation** | Complete & Verified | Compiles cleanly with `g++ -std=c++17 -Wall -Wextra -pedantic` (0 errors, 0 warnings). |
| **Board Renderer** | Complete & Verified | Full 111-column rectangular perimeter renders via `cout << board` with live updates. |
| **Player Operators** | Complete & Verified | All operators (`+`, `-`, `+=`, `-=`, `>`, `<`, `==`, `<<`, `>>`) verified by automated test suite. |
| **28 Named Classes** | Complete & Verified | All 22 Cities, 4 Airports, and 2 Utilities derive from `CityProperty`/`AirportProperty`/`UtilityProperty` -> `Property`. |
| **Rent Calculations** | Complete & Verified | Polymorphic `Property*->calculateRent()`: City (20%), Airport ($25-$200), Utility (4x/10x dice). |
| **Taxes & Cards** | Complete & Verified | Earnings Tax (10%), Premium Tax ($75), shuffled Treasure & Surprise decks without replacement. |
| **Prison Logic** | Complete & Verified | Just Visiting vs Go To Prison; $50 exit fee or automatic release after 2 skipped turns. |
| **Player Trading** | Complete & Verified | Atomic `TradeOffer` validation and execution for properties, cash, and combinations. |
| **Bankruptcy & Win** | Complete & Verified | Asset clearance on bankruptcy; sole survivor win and 100-turn limit cash tiebreaker. |
| **CLI & Menus** | Complete & Verified | Main menu with input validation, rules screen, OOP explanation, and interactive test runner. |

---

## 6. Known Scope Boundaries (Out of Scope for End-Sem)
- No GUI / graphics libraries (terminal CLI only).
- No network multiplayer.
- No color-group monopolies or house/hotel building.
- No mortgages or auctions.
