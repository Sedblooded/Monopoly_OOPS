# Monopoly: Global Edition — C++ OOP Midterm Project Specification

**Document for:** Antigravity coding agent  
**Language:** C++17  
**Initial interface:** Terminal / CLI only  
**Players per game:** 2–4 human players  
**Team size:** 3–4 students  
**Submission target:** Working midterm demo + viva  
**Reference board:** The user-provided Global Edition screenshot. The reference image is included in the accompanying ZIP bundle as `global_monopoly_reference.jpeg`. Use its 40-space order, city names, prices, corner placement, and general rectangular layout. The written requirements below are authoritative.

---

## 1. Project goal

Build a playable, terminal-based, global-themed Monopoly-inspired game. Players travel around a 40-space board, buy cities, airports and utilities, pay rent, collect rewards, pay taxes, encounter Treasure and Surprise cards, and compete until one active player remains or the configured turn limit is reached.

The project is primarily an **OOP midterm demonstration**, not a full commercial Monopoly clone. It must remain small enough for students to explain in a viva. Use ordinary, readable C++ that looks like a thoughtful student project: straightforward names, short methods, clear logic, and comments only where they help. Do not overengineer it.

### Non-negotiable constraints

1. Use **C++17** and standard library facilities only.
2. Do **not** use inheritance, virtual functions, polymorphism, templates written by the team, advanced design patterns, external libraries, networking, databases, or a GUI in the initial MVP.
3. Demonstrate classes and objects, encapsulation, constructors, and operator overloading.
4. Every purchasable city, airport and utility must have **its own named class**. There are 28 purchasable spaces in this board.
5. Keep declaration, definition and test-drive files separate as described in Section 8.
6. The terminal board renderer is a **core deliverable**, not an optional decoration. `cout << board` must draw the full rectangular perimeter board and update to reflect the current game state.
7. Do not start by generating a huge amount of code. Implement in small compilable stages and test each stage.
8. Do not silently change the tile names, positions, or prices specified below. If a value is intentionally undefined, use the simple rule defined in this document.

---

## 2. Product experience

### 2.1 Main menu

The application should open with a simple menu similar to:

```text
========================================
        MONOPOLY: GLOBAL EDITION
========================================
1. Start New Game
2. View Rules
3. View OOP Concepts
4. Exit
Enter choice:
```

Menu behavior:

- **Start New Game:** ask for 2–4 player names and start a new game.
- **View Rules:** explain the movement, purchasing, rent, tax, Treasure, Surprise, prison, bankruptcy and winning rules.
- **View OOP Concepts:** show a short, truthful summary of concepts implemented in the code.
- **Exit:** terminate cleanly.

The game must use `cin` and `cout` for interaction. Validate menu input: if the user enters a non-number or a value outside the menu range, clear the input error and reprompt instead of entering an infinite loop.

### 2.2 Starting a game

- Support **2–4 human players**.
- Give each player **$1,500** starting cash.
- Player names may contain spaces; use `getline` appropriately.
- All players start at position `0` (Start) and are active.
- The game uses two six-sided dice. Each turn, roll both and move by their total.
- For the MVP, rolling doubles does **not** grant an additional turn.
- Display a turn number and identify whose turn it is.

### 2.3 Turn flow

A normal turn should follow this sequence:

1. Show the current board with `cout << board`.
2. Show the current player's name, cash balance, position and jail status (if applicable).
3. Wait for the player to roll the dice.
4. Display both dice and their total.
5. Move the player and process passing Start.
6. Display the destination tile using its full name.
7. Apply the tile's effect: purchase offer, rent, tax, card, prison or no action.
8. Update ownership, balances, player markers and the board display state.
9. Show the updated board and a concise turn summary.
10. Proceed to the next active player.

For an unowned purchasable space, offer **Buy** or **Skip**. Only allow a purchase when the player is active, the property is unowned, and the player has enough cash. If a player already owns the space, do not charge rent to them.

### 2.4 End conditions

- A player becomes bankrupt if they cannot pay a required rent or fee in full.
- A bankrupt player is marked inactive and is skipped on future turns.
- To keep asset handling simple, properties owned by a bankrupt player return to the bank and become unowned again.
- The game ends when one active player remains. Announce them as the winner.
- Include a configurable safety cap of **100 individual player turns** to prevent a demo game running indefinitely. If this cap is reached, the active player with the highest cash balance wins; explain this tie-break in the Rules menu.
- If two or more players tie for the highest balance at the turn cap, announce a tie instead of choosing arbitrarily.

---

## 3. Full 40-space Global Edition board

Use this exact order and spelling. Position `0` is the top-left corner in the terminal layout. The sequence travels across the top to the right, down the right edge, across the bottom from right to left, and up the left edge to position `0`.

| Position | Tile name | Category | Purchase price / effect |
|---:|---|---|---:|
| 0 | Start | Special corner | Collect $200 when passing or landing on Start |
| 1 | Salvador | City | $60 |
| 2 | Treasure | Card space | Draw a Treasure card |
| 3 | Rio | City | $60 |
| 4 | Earnings Tax | Tax | Pay 10% of current cash, rounded down to whole dollars |
| 5 | TLV Airport | Airport | $200 |
| 6 | Tel Aviv | City | $100 |
| 7 | Haifa | City | $110 |
| 8 | Surprise | Card space | Draw a Surprise card |
| 9 | Jerusalem | City | $120 |
| 10 | Passing by / In Prison | Prison corner | Just visiting unless the player has been sent to prison |
| 11 | Venice | City | $130 |
| 12 | Power Company | Utility | $150 |
| 13 | Milan | City | $140 |
| 14 | Rome | City | $160 |
| 15 | MUC Airport | Airport | $200 |
| 16 | Frankfurt | City | $180 |
| 17 | Treasure | Card space | Draw a Treasure card |
| 18 | Munich | City | $190 |
| 19 | Berlin | City | $200 |
| 20 | Vacation | Special corner | No effect; no money is collected or held |
| 21 | Shenzhen | City | $210 |
| 22 | Surprise | Card space | Draw a Surprise card |
| 23 | Beijing | City | $220 |
| 24 | Shanghai | City | $240 |
| 25 | CDG Airport | Airport | $200 |
| 26 | Lyon | City | $260 |
| 27 | Water Company | Utility | $150 |
| 28 | Toulouse | City | $270 |
| 29 | Paris | City | $280 |
| 30 | Go to Prison | Special corner | Move directly to position 10; do not collect Start money during this move |
| 31 | Liverpool | City | $290 |
| 32 | Manchester | City | $300 |
| 33 | Treasure | Card space | Draw a Treasure card |
| 34 | London | City | $320 |
| 35 | JFK Airport | Airport | $200 |
| 36 | Surprise | Card space | Draw a Surprise card |
| 37 | San Francisco | City | $360 |
| 38 | Premium Tax | Tax | Pay $75 |
| 39 | New York | City | $400 |

### Board counts

- 22 city properties
- 4 airports
- 2 utilities
- 12 non-purchasable spaces
- 40 spaces total

The names and prices above are taken from the user-provided Global Edition reference image. This is a custom global-themed variant, so use the simplified gameplay rules in this document rather than pretending it reproduces every official rule from another Monopoly edition.

---

## 4. Purchasable property classes

Every purchasable space must have its own named class. **Do not replace all of them with a single generic Property class. Do not use inheritance.** To prevent the implementation from becoming unnecessarily repetitive, the named classes may contain a small shared `PropertyData` helper object through composition. Composition is allowed; inheritance is not. The named class must remain a real class with its own constructor and access to its own configured property data.

### 4.1 City classes (22)

1. `Salvador`
2. `Rio`
3. `TelAviv`
4. `Haifa`
5. `Jerusalem`
6. `Venice`
7. `Milan`
8. `Rome`
9. `Frankfurt`
10. `Munich`
11. `Berlin`
12. `Shenzhen`
13. `Beijing`
14. `Shanghai`
15. `Lyon`
16. `Toulouse`
17. `Paris`
18. `Liverpool`
19. `Manchester`
20. `London`
21. `SanFrancisco`
22. `NewYork`

### 4.2 Airport classes (4)

1. `TLVAirport`
2. `MUCAirport`
3. `CDGAirport`
4. `JKFAirport`

### 4.3 Utility classes (2)

1. `PowerCompany`
2. `WaterCompany`

### 4.4 What every purchasable class represents

Each class should be configured with:

- Display name
- Board position
- Purchase price
- Base rent or a rent rule appropriate for that category
- Current owner index (`-1` means unowned)
- A constructor that initializes its state correctly
- Read-only getters for name, position, price, rent and owner
- A controlled method to assign or clear ownership after a successful purchase or bankruptcy

Keep the fields private. The game must not directly modify private property fields.

### 4.5 Simplified rent rules

The prices are visible in the reference image, but rent amounts are not. For a consistent, easy-to-explain game, use these custom rules and display them in the Rules menu:

- **City:** base rent is 20% of its purchase price (`price / 5`). The result is a whole dollar amount for all prices in the table. Ignore color groups and houses/hotels in this MVP.
- **Airport:** rent depends on how many airports the same player owns: 1 airport = $25; 2 = $50; 3 = $100; 4 = $200.
- **Utility:** if the owner has one utility, rent is four times the current dice total; if the owner has both utilities, rent is ten times the current dice total.
- A player who lands on their own property pays no rent.
- Property rent is transferred from the visitor to the owner. If the visitor cannot pay the full amount, the visitor goes bankrupt and all their properties return to the bank, per Section 2.4.

Do not invent extra multipliers or color-group behavior.

---

## 5. Special spaces and card behavior

### 5.1 Start (position 0)

- Award $200 when a player passes Start or lands exactly on it.
- When movement goes directly to prison from position 30 or a card, do not give the Start reward.
- Report the reward as a clear transaction, e.g. `Uvan collected $200 for passing Start.`

### 5.2 Jail / Passing by / In Prison (position 10)

- Landing on position 10 through normal dice movement means **Just Visiting**; do not jail the player.
- A player sent to prison must be moved to position 10 and have `inPrison = true`.
- At the start of a jailed player's turn, offer two choices: pay $50 and take a normal turn, or remain in prison and skip the turn.
- After two skipped turns, release the player automatically at the start of their next turn and let them play normally.
- Keep the jail logic simple and consistent. Do not implement cards to get out of jail, doubles-based release, or a full official ruleset.

### 5.3 Go to Prison (position 30)

- Send the player directly to position 10, mark them as in prison, and end their turn.
- Do not treat the movement as an ordinary loop around the board and do not award $200 for passing Start.

### 5.4 Treasure spaces (positions 2, 17, 33)

Treasure cards should all be rewards. Use a small predefined list, randomly select a card, print its message and apply the effect. Suggested cards:

- Collect $50.
- Collect $100.
- Collect $150.
- Collect $200.
- Collect $50 from every other active player who can afford it; if a player cannot pay, do not make that player bankrupt for this card—skip that payment.
- Collect $25 from the bank for each property currently owned, up to a maximum of $100.

If these last two cards complicate the MVP, replace them with further fixed cash rewards. Keep card actions explicit and testable. Do not add a separate class per card unless necessary.

### 5.5 Surprise spaces (positions 8, 22, 36)

Surprise cards may reward or penalize a player. Use a small predefined list such as:

- Collect $100.
- Collect $50.
- Pay $50 to the bank.
- Pay $100 to the bank.
- Move forward 3 spaces and apply the destination tile's effect once.
- Go directly to prison.

Do not repeatedly draw cards because of an accidental recursive landing loop. If a Surprise card moves a player, process its result deliberately. Direct movement to prison must not award the Start reward.

### 5.6 Taxes

- **Earnings Tax:** pay 10% of current cash, rounded down to a whole dollar.
- **Premium Tax:** pay $75.
- Check affordability before deducting tax. If the player cannot pay, apply the bankruptcy rule.

### 5.7 Vacation (position 20)

- No effect in the MVP.
- Do not implement a pot of money or a payout on this space.

---

## 6. Required OOP concepts and operator overloading

Do not use concepts that the students have not covered. The implementation should demonstrate classes/objects, private state, public methods, constructors and overloaded operators clearly.

### 6.1 Encapsulation

- Use private members for player cash, position, owner state and other mutable data.
- Expose meaningful public methods such as `getCash()`, `getPosition()`, `canAfford(amount)`, `receive(amount)`, `pay(amount)`, `moveTo(position)` and `setOwnerIndex(...)`.
- Validate values inside methods where appropriate. Avoid public fields for the main game state.

### 6.2 Constructors

Use constructors to initialize players, properties, board spaces and game state. Constructor overloading may be included where it makes a class easier to create, but do not add pointless overloads simply to increase the count.

### 6.3 Player score operators

For the MVP, **score means the player's cash balance**. Property ownership is shown separately and does not change the score operators.

Implement and test:

- `Player operator+(int amount) const` — return a copy of the player with an increased cash balance; do not modify the original object.
- `Player operator-(int amount) const` — return a copy with a decreased cash balance when the amount is valid and affordable. If the requested deduction is invalid, choose and document a safe behavior rather than silently producing a negative balance.
- `Player& operator+=(int amount)` — add money to the current player.
- `Player& operator-=(int amount)` — subtract money from the current player. The `Game` must check affordability before using this for an actual payment.
- `bool operator>(const Player& other) const` — compare cash balances.
- `bool operator<(const Player& other) const` — compare cash balances.
- `bool operator==(const Player& other) const` — compare cash balances.
- `friend std::ostream& operator<<(std::ostream& out, const Player& player)` — display player name and cash cleanly.

Use overloads where they improve clarity. Game actions must still use explicit methods for semantically specific operations such as buying property, going to prison and declaring bankruptcy.

### 6.4 Board stream operator (mandatory and especially important)

The board renderer is a core grading/demo feature. Implement:

```cpp
friend std::ostream& operator<<(std::ostream& out, const Board& board);
```

Define the overload in the implementation file associated with `Board` (for example, `Board.cpp` in a modular layout, or `definitions.cpp` in a compact layout). The CLI must print the board using this exact form:

```cpp
std::cout << board;
```

The operator must return `out` so stream chaining works. It must draw the full 40-space rectangular perimeter from live board/game data. **It must not print a numbered list, a one-column list, or only the current tile.**

The `Board` class should own or access the 40-space layout and the 28 named purchasable-property objects. A small `PropertyData` helper stored by composition is allowed to avoid 28 copies of the same state-handling code. There must still be a separate named class for every purchasable city, airport, and utility. Do not use a base property class or inheritance.

The renderer must read the real current state: tile names/types, purchase prices, ownership, player positions, player count, active player, current turn, last dice roll, and last action. Do not maintain a second independent copy of cash balances, owners, or positions that can become stale. If the board stores a non-owning pointer to the stable `Player[4]` array for display, document its lifetime and update the current-turn metadata before each print.

The full cell format, orientation, terminal width, centre panel, and acceptance tests are specified in Section 7. Follow that section exactly.

### 6.5 `cin`, `cout`, and the input stream operator

Use standard input/output for the actual game. Handle invalid numeric input safely: call `cin.clear()` after a failed extraction, discard the remainder of the bad input line, and ask again. Use full-line input for player names so names such as `Uvan Rishee` are accepted.

The project should also demonstrate overloaded input for `Player`:

```cpp
friend std::istream& operator>>(std::istream& in, Player& player);
```

Define this in the implementation file associated with `Player` (for example, `Player.cpp` in a modular layout, or `definitions.cpp` in a compact layout). It should read the player's **name only**, using full-line input (for example, `std::getline(in >> std::ws, player.name)`), while preserving the default initial cash of $1,500, starting position 0, and active status. It must not allow the user to set arbitrary cash or position through this operator. Use it when entering player names or in a small, clearly explained test path. Check for an empty name and reprompt.

Required practical demonstrations:

```cpp
Player player;
std::cin >> player;      // reads a name, leaves normal start state intact
std::cout << player;     // prints the player's summary
std::cout << board;      // prints the full, live board
```

Keep the standard menu/purchase prompts readable. Do not create awkward input formats just to show an overloaded operator.

### 6.6 Friend functions

Use a friend declaration where it has a clear purpose, especially for the stream insertion operators that need to read private state. Do not make every function a friend and do not use friendship as a shortcut around encapsulation.

---

## 7. Mandatory terminal board rendering specification — highest-priority feature

**Do not treat board printing as a final cosmetic task. Build the static renderer early, test its geometry, and then connect it to live game state.** The output should resemble the supplied Global Edition screenshot: an outer ring of tiles around a central information area. A plain-text terminal cannot reproduce images, gradients, flags, dice art, or rounded corners, but it can reproduce the board's shape, tile order, prices, player positions, ownership, and information hierarchy.

### 7.1 Exact orientation and route around the board

Use an 11-by-11 conceptual grid. Only the perimeter cells are tiles; the interior is the central status panel.

- Top row, left to right: positions `0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10`.
- Right edge, top to bottom, excluding corners: positions `11, 12, 13, 14, 15, 16, 17, 18, 19`.
- Bottom row, **left to right**: positions `30, 29, 28, 27, 26, 25, 24, 23, 22, 21, 20`.
- Left edge, top to bottom, excluding corners: positions `39, 38, 37, 36, 35, 34, 33, 32, 31`.

Required corners must match the user's reference image:

- top-left: `00 START`
- top-right: `10 PASS BY / PRISON`
- bottom-right: `20 VACATION`
- bottom-left: `30 GO PRISON`

**Do not substitute the classic US board's corner orientation.** This is the custom Global Edition board from the user's screenshot.

A simple and reliable position-to-grid mapping is:

- `grid[0][column] = column` for columns 0 through 10.
- `grid[row][10] = 10 + row` for rows 1 through 9.
- `grid[10][column] = 30 - column` for columns 0 through 10.
- `grid[row][0] = 40 - row` for rows 1 through 9.
- The inner cells (`row 1..9`, `column 1..9`) are not board tiles; they are reserved for the status panel.

The mapping above is guidance for the display only. Actual gameplay positions still follow the same sequence `0 → 1 → ... → 39 → 0`.

### 7.2 Tile-cell format and fixed width

All tile cells on each edge must have the same width and the same number of content lines. Use a compact fixed-width cell so the 11-tile top/bottom edge fits in roughly 110–120 terminal columns. Use an inner cell width of about 9 characters, including consistent padding, and make the width a single constant so it can be adjusted in one place.

Every tile cell must contain three aligned content lines:

1. Position plus short name, e.g. `01 SALV.` or `35 JKFAIR`.
2. Purchase price and rent for purchasable spaces, or a special-effect label, e.g. `B$60 R$12`, `B200 R25`, `TAX 10%`, `TREASURE`, `SURPRISE`, `PRISON`, `VACATION`.
3. Ownership and occupant markers, e.g. `O- P-`, `O1 P2`, or `O2 P134`.

Examples of abbreviations to fit the cell:

| Position / full name | Suggested board label |
|---|---|
| Salvador | `01 SALV.` |
| Earnings Tax | `04 EARNTX` |
| TLV Airport | `05 TLVAIR` |
| Tel Aviv | `06 TELAV` |
| Jerusalem | `09 JERUS.` |
| Passing by / In Prison | `10 PRISON` |
| Power Company | `12 POWRCO` |
| Frankfurt | `16 FRANKF` |
| Shenzhen | `21 SHENZH` |
| Shanghai | `24 SHANGH` |
| CDG Airport | `25 CDGAIR` |
| Water Company | `27 WTRCO` |
| Go to Prison | `30 GOJAIL` |
| Manchester | `32 MANCHE` |
| San Francisco | `37 SANFR` |
| Premium Tax | `38 PMTAX` |
| New York | `39 NEWYRK` |

The exact abbreviation can differ slightly to satisfy the chosen cell width, but it must remain consistent. The **full tile name** must always be printed in landing messages and in the Rules/board information output.

Use clear marker semantics:

- `O-` means unowned; `O1` means owned by player 1; `O2` means owned by player 2, etc.
- `P-` means no player is on the tile; `P13` means players 1 and 3 occupy it; `P1234` means all four are on it.
- The centre-panel legend maps `P1`–`P4` to each player's name. The owner marker must not be confused with an occupant marker.
- For non-purchasable tiles, show `O-` and the live occupant markers; do not display a purchase price.
- For a property, row 2 shows its configured price and base rent or rent rule. Use short labels rather than letting long text overflow.

The renderer may optionally use ANSI colours, but it must remain fully legible with colour disabled and must not require Unicode box-drawing characters. ASCII borders are safest for a basic terminal.

### 7.3 Board borders and rectangular layout

The output must have:

- a top edge of 11 tile cells, ordered `0` to `10`;
- nine side levels, each containing one left-edge tile, the central information area, and one right-edge tile;
- a bottom edge of 11 tile cells, ordered `30` down to `20` from left to right;
- horizontal borders that line up; no ragged widths or tile text spilling into adjacent cells.

Use a single helper to format a tile cell into the three content lines and a single helper to print a row of cells. Do not hand-write 40 separate printing blocks. The renderer should build each top/bottom row from the same cell-formatting function used by the side edges.

### 7.4 Example of the required visual style

Below is a correctly aligned example layout for a 2-player snapshot. It shows every one of the 40 positions: top edge `0–10`, right edge `11–19`, bottom edge `30–20` from left to right, and left edge `39–31` from top to bottom. The sample ownership and player locations are illustrative; the real game must generate them dynamically. Use exactly the same fixed-width approach, even if you choose slightly different abbreviations.

```text
+---------+---------+---------+---------+---------+---------+---------+---------+---------+---------+---------+
|00 START |01 SALV. |02 TREAS.|03 RIO   |04 EARNTX|05 TLVAIR|06 TELAV |07 HAIFA |08 SURPR.|09 JERUS.|10 PRISON|
|GO +$200 |$60 R$12 |CARD     |$60 R$12 |TAX 10%  |$200 AIR |$100 R$20|$110 R$22|CARD     |$120 R$24|JUST VIS.|
|O- P-    |O1 P1    |O- P-    |O- P-    |O- P-    |O- P-    |O- P-    |O- P-    |O- P-    |O- P-    |O- P-    |
+---------+---------+---------+---------+---------+---------+---------+---------+---------+---------+---------+
+---------+                                                                                         +---------+
|39 NEWYRK|MONOPOLY: GLOBAL EDITION                                                                 |11 VENICE|
|$400 R$80|C++ OOP MIDTERM PROJECT | TERMINAL MODE                                                  |$130 R$26|
|O- P-    |Turn: 3 | Current player: P2 - Tharun                                                    |O- P-    |
+---------+                                                                                         +---------+
+---------+                                                                                         +---------+
|38 PMTAX |Current cash: $1,450 | Position: 17 - Treasure                                           |12 POWRCO|
|TAX $75  |Last roll: 3 + 5 = 8                                                                     |$150 UTIL|
|O- P-    |Last action: Tharun drew Treasure and collected $100.                                    |O- P-    |
+---------+                                                                                         +---------+
+---------+                                                                                         +---------+
|37 SANFR |                                                                                         |13 MILAN |
|$360 R$72|PLAYERS / TOKENS                                                                         |$140 R$28|
|O- P-    |P1: Uvan | Cash: $1,350 | Position: 1 - Salvador                                         |O- P-    |
+---------+                                                                                         +---------+
+---------+                                                                                         +---------+
|36 SURPR.|P2: Tharun | Cash: $1,450 | Position: 17 - Treasure                                      |14 ROME  |
|CARD     |P3/P4: shown when a 3- or 4-player game is active                                        |$160 R$32|
|O- P-    |                                                                                         |O- P-    |
+---------+                                                                                         +---------+
+---------+                                                                                         +---------+
|35 JKFAIR|MARKER LEGEND                                                                            |15 MUCAIR|
|$200 AIR |O1 = property owned by Player 1; O- = property not owned                                 |$200 AIR |
|O- P-    |P13 = players 1 and 3 occupy this tile; P- = nobody here                                 |O- P-    |
+---------+                                                                                         +---------+
+---------+                                                                                         +---------+
|34 LONDON|Property owner and current occupants are separate values.                                |16 FRANKF|
|$320 R$64|                                                                                         |$180 R$36|
|O- P-    |RULES QUICK VIEW                                                                         |O- P-    |
+---------+                                                                                         +---------+
+---------+                                                                                         +---------+
|33 TREAS.|Start: collect $200 when passing or landing in normal movement.                          |17 TREAS.|
|CARD     |City rent = 20% of purchase price; no houses/hotels in MVP.                              |CARD     |
|O- P-    |Airport rent depends on how many airports the owner has.                                 |O- P2    |
+---------+                                                                                         +---------+
+---------+                                                                                         +---------+
|32 MANCHE|Utility rent: 4x dice total for one; 10x for both utilities.                             |18 MUNICH|
|$300 R$60|Treasure gives a reward; Surprise may reward or penalize.                                |$190 R$38|
|O- P-    |Prison: pay $50 to leave or skip a turn; release after two skips.                        |O- P-    |
+---------+                                                                                         +---------+
+---------+                                                                                         +---------+
|31 LIVERP|                                                                                         |19 BERLIN|
|$290 R$58|Press Enter to roll; choose 1 to buy or 2 to skip when asked.                            |$200 R$40|
|O- P-    |Full tile names appear in turn messages and the rules menu.                              |O- P-    |
+---------+                                                                                         +---------+
+---------+---------+---------+---------+---------+---------+---------+---------+---------+---------+---------+
|30 GOJAIL|29 PARIS |28 TOUL. |27 WTRCO |26 LYON  |25 CDGAIR|24 SHANGH|23 BEIJNG|22 SURPR.|21 SHENZH|20 VACATN|
|GO JAIL  |$280 R$56|$270 R$54|$150 UTIL|$260 R$52|$200 AIR |$240 R$48|$220 R$44|CARD     |$210 R$42|NO ACTION|
|O- P-    |O- P-    |O- P-    |O- P-    |O- P-    |O- P-    |O- P-    |O- P-    |O- P-    |O- P-    |O- P-    |
+---------+---------+---------+---------+---------+---------+---------+---------+---------+---------+---------+
```

The code should generate the display from tile data instead of hard-coding this sample. Keep every tile cell at the same width, keep the central area padded to the same width as the board, and never allow a name or message to push a border out of alignment. On a narrow terminal, use shorter labels or recommend maximizing the window; do not change the board to a list.

### 7.5 Central information panel

The central area should be approximately the width of the nine empty grid columns. It must adapt to the number of players and display live values, including:

- `MONOPOLY: GLOBAL EDITION` title;
- turn number and current player;
- current player's cash balance, position, and prison status if relevant;
- each active player's marker, name, and cash balance;
- last dice values and total;
- last action / transaction summary;
- a short marker legend and an instruction appropriate to the current state.

The central panel must not be hardcoded to two players or to one player's name. It must handle 2, 3, and 4 players. If text exceeds the panel width, wrap or truncate it safely without corrupting the board. If the panel has fewer lines of text than the side layout, pad with spaces; do not alter the tile-cell widths.

### 7.6 Correct state updates

The renderer must update after:

- a player moves;
- a player passes or lands on Start;
- a property is purchased;
- rent or tax is paid;
- a Treasure/Surprise card changes cash or position;
- a player is sent to or released from prison;
- a player becomes bankrupt and their properties return to the bank;
- the current player or turn number changes.

Do not cache a stale copy of owner or position data. Prefer reading directly from the stable `Player` objects and property data at render time. If `Board` stores a non-owning pointer to players for display, set it once to the stable game-owned array and document why it remains valid. Keep the player count and current turn as display context, not as a second source of truth for their cash or positions.

### 7.7 Mandatory board demo tests

Before claiming the renderer is complete, test and show these cases:

1. New game with 2 players: all 40 positions render in a rectangle.
2. New game with 3 players: central panel and marker legend adapt correctly.
3. New game with 4 players: markers fit within each cell.
4. Corners are in the reference-image orientation and every edge follows the order in Section 7.1.
5. Cell widths and horizontal/vertical borders align.
6. A player marker updates after movement and can share a tile with another marker.
7. Owner marker changes after a purchase.
8. Owner marker clears after bankruptcy releases the property.
9. Current-player, balance, last-roll and last-action panel updates after a turn.
10. `std::cout << board` calls the overloaded board renderer.
11. The output is readable in a plain monochrome terminal.
12. The board does not shrink to 16 spaces, become a vertical list, or omit a tile if the terminal is narrow; use abbreviations and document the recommended terminal width instead.

## 8. File organization and declaration/definition separation

**The exact file layout and number of files are the Antigravity agent's choice.** Do not require the project to use exactly three source files, and do not require every class declaration to be placed in one large header. The non-negotiable requirement is clean separation: declarations belong in header files, method/operator definitions belong in corresponding implementation (`.cpp`) files, and `main.cpp` remains a small test-drive/application entry point.

The agent may choose a compact layout if it keeps the code readable, or a modular layout that groups classes into separate headers and implementation files. For example, either of these approaches is acceptable; the examples are illustrative, not mandatory.

**Compact option:**

```text
Monopoly_Global/
├── declarations.h
├── definitions.cpp
├── main.cpp
└── README.md
```

**Modular option:**

```text
Monopoly_Global/
├── include/
│   ├── Player.h
│   ├── Board.h
│   ├── Dice.h
│   ├── Game.h
│   ├── CLIController.h
│   └── properties/        # headers for the 28 named purchasable-space classes, grouped as appropriate
├── src/
│   ├── Player.cpp
│   ├── Board.cpp
│   ├── Dice.cpp
│   ├── Game.cpp
│   ├── CLIController.cpp
│   └── properties/        # matching implementations where useful
├── main.cpp
└── README.md
```

The agent should choose whichever structure makes this submission easiest to understand, compile, test, and explain in a viva. It may use several related classes in one header/source pair or split them further when that improves clarity. Do not create files merely to inflate the file count, but do not force all declarations into a single file either. Every source layout must compile cleanly and the README must state the real build command.

### Declaration/header files

Header files contain the relevant class declarations, private data-member declarations, constructors and method signatures, operator declarations, and friend declarations. They should include what they need, use include guards or `#pragma once`, and avoid long method bodies where practical. Place each declaration in the header chosen for that class or group of closely related classes. All 28 purchasable spaces must still have their own named class, even if some declarations share a header.

### Implementation/source files

Implementation (`.cpp`) files contain the method and constructor definitions, operator implementations, board initialization/rendering, game rules, CLI behavior, and implementation-only helpers. The agent decides whether these definitions live in one `definitions.cpp` or in matching files such as `Player.cpp`, `Board.cpp`, `Game.cpp`, `CLIController.cpp`, and property-specific source files. Avoid duplicate definitions and ensure each implementation includes the header that declares it.

### `main.cpp`

Keep this file as the test drive / entry point. It should create the `CLIController` and call `run()`. It must not contain menus, game rules, the full board renderer, or the full turn loop. Keep it small enough to explain in one minute during the viva. Include whichever project header declares `CLIController`.

Example shape only:

```cpp
#include "CLIController.h" // Or the chosen header that declares CLIController.

int main() {
    CLIController app;
    app.run();
    return 0;
}
```

For a compact layout, the include may instead be `declarations.h`. Adapt the include and method name to the chosen file structure, but retain the principle: `main.cpp` is small.

### Build command

The agent must provide a working C++17 compile command matching the layout it actually chooses, and include the exact build/run commands in `README.md`. For example, with an `include/` and `src/` layout on a typical Unix-like shell:

```bash
g++ -std=c++17 -Wall -Wextra -pedantic -Iinclude main.cpp src/*.cpp src/properties/*.cpp -o monopoly_global
```

If the agent chooses the compact layout, list the files used in that layout instead (for example, `main.cpp definitions.cpp`). Do not leave a build command that references files or directories that do not exist. Fix project warnings where practical and do not rely on IDE-specific project settings.

---

## 9. Recommended class responsibilities

The following classes are appropriate. Do not add a class just to inflate the count.

### `Player`

Store private data such as name, cash, current position, active/bankrupt state, jail state and skipped jail turns. Provide a default constructor that initializes cash to $1,500, position to 0, active status to true, and jail counters to zero. Provide methods for reading state, receiving money, checking affordability, paying money, moving and updating jail status. Implement the required score operators and friend stream operators here.

### 28 named property classes

Each city, airport and utility has an independent class and constructor with its fixed configuration. If needed, each class can contain a `PropertyData` helper object so repeated purchase/ownership logic is not copied 28 times. This is composition, **not inheritance**. Game logic may access each property's data through a controlled accessor and map board positions to the right property.

### `Dice`

Provide a method that rolls two numbers in the range 1–6 and makes both values and their total available to the game. Use a standard random number engine seeded once, not `rand()` seeded on every roll.

### `Board`

Store the 40 tile definitions in the correct order, provide position lookup, and implement the complete rectangular board renderer. The overloaded `operator<<` is mandatory. Keep tile name, type, and position information in one clear place so rendering does not have to guess it.

### `Game`

Coordinate player turns, movement, Start rewards, purchases, rent, taxes, card effects, prison, bankruptcy, the end condition and winner declaration. It should call player/property methods rather than directly changing private fields.

### `CLIController` (required interface layer)

Use a `CLIController` class to handle the main menu, rules display, input validation, player setup, turn prompts, and calls that display the board. It must call the `Game` model rather than duplicate game rules. This class is the terminal interface implementation and must be declared in the chosen header structure and defined in the corresponding implementation file. Those may be `declarations.h` and `definitions.cpp` or separate `CLIController.h` and `CLIController.cpp` files, according to the agent's chosen layout. Keeping it separate makes a future GUI possible without rewriting game rules. `main.cpp` should only create the controller and call its public start/run method.

---

## 10. Board and property data design recommendation

To honor the requirement for individual property classes without writing 28 unrelated purchase systems, use composition instead of inheritance:

- A small encapsulated `PropertyData` helper can store the common fields: name, board position, price, base rent, owner index, category and any category-specific information.
- Each named property class contains its own `PropertyData` member and constructs it with that property's actual values.
- The `Game` maps a purchasable board position to the associated property data using a clearly named helper such as `propertyAtPosition(position)`.
- The game and board renderer use the same ownership state. Avoid a second separate ownership variable that could disagree with the named property class.
- Do not write a `BaseProperty` class and derive the 28 classes from it; that would be inheritance and is outside the syllabus.

If this helper creates too much complexity, use direct private members in each named class and a simple explicit position-to-property lookup. Prefer the clearest code over an unnecessarily clever generic design.

---

## 11. Input validation and code quality

- Validate player count (2–4).
- Validate all menu choices and purchase decisions.
- Recover cleanly from non-numeric input using `cin.clear()` and discarding the bad line.
- Use `getline` to support player names with spaces; handle leftover newlines after numeric input.
- Never allow a property to have two owners.
- Never allow an inactive player to take a turn.
- Validate affordability before deductions.
- Avoid negative purchase prices, rent, tax or card amounts.
- If a player goes bankrupt, clear their ownerships and remove them from future turns.
- Seed the random engine once per game/application.
- Keep methods reasonably short and give variables meaningful names.
- Prefer familiar loops and conditionals over clever one-liners.
- Do not create fake complexity for the sake of OOP marks. Each class must have a clear responsibility.
- Write comments in a natural student style. Do not add claims such as “AI-generated,” and do not make the code falsely claim to have been authored by a specific person.

---

## 12. Implementation plan for Antigravity

Implement in these stages. Compile and run after each stage rather than generating everything before the first build.

### Stage 1 — skeleton and build

- Create the chosen project file structure; do not assume it must contain exactly three code files.
- Add the header declarations and their corresponding implementation files, plus a minimal `main.cpp`.
- Verify the build command for the chosen layout works.

### Stage 2 — Player and operators

- Implement `Player` constructors, encapsulated balance methods and position methods.
- Implement `+`, `-`, `+=`, `-=`, `>`, `<`, `==` and `operator<<` for `Player`.
- Add a small test/demo path proving original-object behavior for `+` and `-`, mutating behavior for `+=` and `-=`, and balance comparisons.

### Stage 3 — all purchasable classes

- Add all 22 city classes, four airport classes and two utility classes.
- Configure every class with the exact name, board position and purchase price from Section 3.
- Ensure ownership is controlled through methods and there are no duplicate owners.

### Stage 4 — basic board renderer FIRST

Before writing the full game mechanics, implement the static 40-space perimeter board and test its spacing/orientation. Then connect the display to live players and property ownership. Add the `Board` stream operator so `cout << board` works. Do not postpone the renderer until the end.

### Stage 5 — movement and purchasing

- Implement dice rolls, player movement, Start rewards, property lookup, purchase offers and ownership updates.
- Reprint the board after movement and purchases to demonstrate dynamic markers.

### Stage 6 — rent and special spaces

- Implement city, airport and utility rent.
- Add tax spaces, Treasure, Surprise, Vacation and prison.
- Add bankruptcy and winner detection.

### Stage 7 — CLI polish and testing

- Implement the main menu, rules and OOP concepts screens.
- Test input error recovery and multi-player turns.
- Verify the board output using every acceptance test in Section 7.6.
- Update `README.md` with build instructions, gameplay rules, class list, operator examples and known simplifications.

### Stage 8 — viva readiness

Ensure each team member can explain at least their assigned classes, how encapsulation is used, why the operators behave as they do, how `cout << board` reaches the renderer, and why inheritance is not used in this version.

---

## 13. Acceptance checklist

Do not mark the project complete until all of these checks pass.

### Compilation and structure

- [ ] The documented C++17 compile command for the chosen layout succeeds.
- [ ] Class declarations are in appropriate header files, their definitions are in corresponding `.cpp` implementation files, and `main.cpp` is only the test drive/startup.
- [ ] The file layout is the agent's considered choice; the specification does not force all declarations into one header or all definitions into one implementation file.
- [ ] `CLIController` handles terminal interaction separately from `Game` rules.
- [ ] `cin >> player`, `cout << player`, and `cout << board` compile and behave as documented.
- [ ] No inheritance or polymorphism is used.
- [ ] All 28 purchasable spaces have their own named class.

### Gameplay

- [ ] Two, three and four-player games can start.
- [ ] Dice values are each between 1 and 6.
- [ ] Players move to the correct position around the 40-tile board.
- [ ] Passing or landing on Start grants $200 exactly once per ordinary move crossing Start.
- [ ] Sending a player directly to prison never grants a Start reward.
- [ ] An unowned property can be bought only when affordable.
- [ ] A property cannot be bought twice or owned by multiple players.
- [ ] Landing on another player's property transfers the correct rent.
- [ ] City, airport and utility rent rules match Section 4.5.
- [ ] Taxes, Treasure and Surprise cards have the documented effects.
- [ ] Just Visiting does not place the player in prison.
- [ ] Go to Prison moves the player to position 10 and ends the turn.
- [ ] Bankruptcy removes the player from the active rotation and releases their properties.
- [ ] The winner or tie is announced correctly.

### Operator overloading

- [ ] `player + amount` returns the documented changed copy without modifying the original.
- [ ] `player - amount` follows the documented valid/invalid amount behavior.
- [ ] `+=` and `-=` update the current player's cash balance.
- [ ] `>`, `<` and `==` compare cash balances.
- [ ] `cout << player` prints a useful player summary.
- [ ] `cout << board` prints the full live 40-tile board.

### Board rendering

- [ ] All forty spaces show at the same time in a rectangle.
- [ ] The four corners and all edge orders match Section 7.1.
- [ ] Tile borders align and labels do not spill into other cells.
- [ ] Prices and special effects are displayed appropriately.
- [ ] Player markers reflect current positions.
- [ ] Ownership markers update after purchase and bankruptcy.
- [ ] The central panel updates after each turn.
- [ ] The renderer remains legible in a plain monochrome terminal.

---

## 14. Scope boundaries — do not implement in the MVP

Do not add these unless the working CLI MVP is complete and the team has extra time:

- GUI, Qt, SFML or other graphics libraries
- Online multiplayer or network play
- Save/load, database or account systems
- Property trading, auctions or mortgages
- Houses, hotels and color-group bonuses
- Officially exhaustive Monopoly card decks
- Complex jail escape rules or “Get Out of Prison Free” cards
- Inheritance, virtual functions or polymorphism
- Unnecessary templates, smart pointers or design patterns

The first priority is a **correct playable game with an excellent terminal board display**.

---

## 15. Final instruction to the coding agent

Read this specification before editing code. Build the required project in the existing workspace if one exists; inspect it before creating or overwriting files. Do not restart an existing implementation from scratch if useful code is already present. Keep the implementation within the taught syllabus, use the exact Global Edition board and prices, support 2–4 human players, and prioritize the live `cout << board` renderer. The chosen defaults for unspecified rules are already documented here; do not pause to ask the user to decide routine implementation details. If a truly blocking ambiguity appears, ask one concise question before making a risky assumption. Compile and run the project, fix errors, verify the acceptance checklist, and clearly report any test that could not be completed. Do not claim a feature works unless it has been tested.


---

## 16. Future GUI compatibility (not part of this submission)

The initial submission is terminal-only. Do not add GUI libraries now. However, keep gameplay methods independent of `cin`, `cout`, and terminal formatting wherever practical:

- `Game` and `Player` perform state changes and enforce game rules.
- `Board` stores board/property state and knows how to render a text view through `operator<<`.
- `CLIController` reads choices and prints messages, and calls `Game` methods.
- A future GUI controller could call the same game methods and display the same state in buttons, labels, and a graphical board.

It is acceptable for `Board::operator<<` to know about text formatting; it is not acceptable for property purchase/rent rules to be embedded in the CLI prompt code. This separation is enough for the MVP. Do not implement the future GUI now.

## 17. Definition of a successful final demo

The final demo should start from the menu and show a real match, not just isolated class tests:

1. Choose **Start New Game** and enter 2, 3, or 4 player names.
2. Print the complete 40-space Global Edition board using `cout << board`.
3. Play at least several turns so that movement and the central information panel visibly change.
4. Purchase one city or airport and show its owner marker update.
5. Land on an owned space and show rent transfer.
6. Trigger at least one special-space effect and show the transaction.
7. Demonstrate player operators in a small test/demo menu or a clear test path, including the fact that `+` and `-` return modified copies while `+=` and `-=` change the current object.
8. Show that the project builds using the README command.

The viva explanation should be honest about the project's simplifications. The goal is a well-structured, playable learning project with a strong board display, not a claim that every official rule is implemented.
