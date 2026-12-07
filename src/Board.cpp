#include "Board.h"
#include "Color.h"
#include <iomanip>
#include <sstream>
#include <stdexcept>

Board::Board()
    : playersDisplay(nullptr), playerCountDisplay(0), currentTurnDisplay(1),
      activePlayerIndexDisplay(0), lastDie1Display(0), lastDie2Display(0),
      lastActionDisplay("Game initialized. Ready to begin!"),
      promptDisplay("Press Enter to begin.") {
    initializeTiles();
}

void Board::initializeTiles() {
    // 0 to 10: Top edge
    tiles[0]  = Tile(0, "Start", "00 START", TileType::START, "GO +$200", nullptr);
    tiles[1]  = Tile(1, "Salvador", "01 SALV.", TileType::CITY, "$60 R$12", &citySalvador);
    tiles[2]  = Tile(2, "Treasure", "02 TREAS.", TileType::TREASURE, "CARD", nullptr);
    tiles[3]  = Tile(3, "Rio", "03 RIO", TileType::CITY, "$60 R$12", &cityRio);
    tiles[4]  = Tile(4, "Earnings Tax", "04 EARNTX", TileType::TAX_EARNINGS, "TAX 10%", nullptr);
    tiles[5]  = Tile(5, "TLV Airport", "05 TLVAIR", TileType::AIRPORT, "$200 AIR", &airportTLV);
    tiles[6]  = Tile(6, "Tel Aviv", "06 TELAV", TileType::CITY, "$100 R$20", &cityTelAviv);
    tiles[7]  = Tile(7, "Haifa", "07 HAIFA", TileType::CITY, "$110 R$22", &cityHaifa);
    tiles[8]  = Tile(8, "Surprise", "08 SURPR.", TileType::SURPRISE, "CARD", nullptr);
    tiles[9]  = Tile(9, "Jerusalem", "09 JERUS.", TileType::CITY, "$120 R$24", &cityJerusalem);
    tiles[10] = Tile(10, "Passing by / In Prison", "10 PRISON", TileType::PRISON, "JUST VIS.", nullptr);

    // 11 to 19: Right edge
    tiles[11] = Tile(11, "Venice", "11 VENICE", TileType::CITY, "$130 R$26", &cityVenice);
    tiles[12] = Tile(12, "Power Company", "12 POWRCO", TileType::UTILITY, "$150 UTIL", &utilityPower);
    tiles[13] = Tile(13, "Milan", "13 MILAN", TileType::CITY, "$140 R$28", &cityMilan);
    tiles[14] = Tile(14, "Rome", "14 ROME", TileType::CITY, "$160 R$32", &cityRome);
    tiles[15] = Tile(15, "MUC Airport", "15 MUCAIR", TileType::AIRPORT, "$200 AIR", &airportMUC);
    tiles[16] = Tile(16, "Frankfurt", "16 FRANKF", TileType::CITY, "$180 R$36", &cityFrankfurt);
    tiles[17] = Tile(17, "Treasure", "17 TREAS.", TileType::TREASURE, "CARD", nullptr);
    tiles[18] = Tile(18, "Munich", "18 MUNICH", TileType::CITY, "$190 R$38", &cityMunich);
    tiles[19] = Tile(19, "Berlin", "19 BERLIN", TileType::CITY, "$200 R$40", &cityBerlin);

    // 20: Bottom-right corner
    tiles[20] = Tile(20, "Vacation", "20 VACATN", TileType::VACATION, "NO ACTION", nullptr);

    // 21 to 29: Bottom edge (track direction 21..29, displayed left-to-right as 30..20)
    tiles[21] = Tile(21, "Shenzhen", "21 SHENZH", TileType::CITY, "$210 R$42", &cityShenzhen);
    tiles[22] = Tile(22, "Surprise", "22 SURPR.", TileType::SURPRISE, "CARD", nullptr);
    tiles[23] = Tile(23, "Beijing", "23 BEIJNG", TileType::CITY, "$220 R$44", &cityBeijing);
    tiles[24] = Tile(24, "Shanghai", "24 SHANGH", TileType::CITY, "$240 R$48", &cityShanghai);
    tiles[25] = Tile(25, "CDG Airport", "25 CDGAIR", TileType::AIRPORT, "$200 AIR", &airportCDG);
    tiles[26] = Tile(26, "Lyon", "26 LYON", TileType::CITY, "$260 R$52", &cityLyon);
    tiles[27] = Tile(27, "Water Company", "27 WTRCO", TileType::UTILITY, "$150 UTIL", &utilityWater);
    tiles[28] = Tile(28, "Toulouse", "28 TOUL.", TileType::CITY, "$270 R$54", &cityToulouse);
    tiles[29] = Tile(29, "Paris", "29 PARIS", TileType::CITY, "$280 R$56", &cityParis);

    // 30: Bottom-left corner
    tiles[30] = Tile(30, "Go to Prison", "30 GOJAIL", TileType::GO_TO_PRISON, "GO JAIL", nullptr);

    // 31 to 39: Left edge (track order 31..39, displayed top-to-bottom as 39..31)
    tiles[31] = Tile(31, "Liverpool", "31 LIVERP", TileType::CITY, "$290 R$58", &cityLiverpool);
    tiles[32] = Tile(32, "Manchester", "32 MANCHE", TileType::CITY, "$300 R$60", &cityManchester);
    tiles[33] = Tile(33, "Treasure", "33 TREAS.", TileType::TREASURE, "CARD", nullptr);
    tiles[34] = Tile(34, "London", "34 LONDON", TileType::CITY, "$320 R$64", &cityLondon);
    tiles[35] = Tile(35, "JFK Airport", "35 JKFAIR", TileType::AIRPORT, "$200 AIR", &airportJFK);
    tiles[36] = Tile(36, "Surprise", "36 SURPR.", TileType::SURPRISE, "CARD", nullptr);
    tiles[37] = Tile(37, "San Francisco", "37 SANFR", TileType::CITY, "$360 R$72", &citySanFrancisco);
    tiles[38] = Tile(38, "Premium Tax", "38 PMTAX", TileType::TAX_PREMIUM, "TAX $75", nullptr);
    tiles[39] = Tile(39, "New York", "39 NEWYRK", TileType::CITY, "$400 R$80", &cityNewYork);
}

Tile& Board::getTile(int position) {
    if (position < 0 || position >= 40) {
        throw std::out_of_range("Board tile position must be between 0 and 39.");
    }
    return tiles[position];
}

const Tile& Board::getTile(int position) const {
    if (position < 0 || position >= 40) {
        throw std::out_of_range("Board tile position must be between 0 and 39.");
    }
    return tiles[position];
}

Property* Board::getPropertyAt(int position) {
    if (position < 0 || position >= 40) {
        throw std::out_of_range("Board property position must be between 0 and 39.");
    }
    return tiles[position].getProperty();
}

const Property* Board::getPropertyAt(int position) const {
    if (position < 0 || position >= 40) {
        throw std::out_of_range("Board property position must be between 0 and 39.");
    }
    return tiles[position].getProperty();
}

int Board::getOwnedAirportsCount(int playerIndex) const {
    int count = 0;
    if (airportTLV.getOwnerIndex() == playerIndex) count++;
    if (airportMUC.getOwnerIndex() == playerIndex) count++;
    if (airportCDG.getOwnerIndex() == playerIndex) count++;
    if (airportJFK.getOwnerIndex() == playerIndex) count++;
    return count;
}

int Board::getOwnedUtilitiesCount(int playerIndex) const {
    int count = 0;
    if (utilityPower.getOwnerIndex() == playerIndex) count++;
    if (utilityWater.getOwnerIndex() == playerIndex) count++;
    return count;
}

void Board::clearPlayerProperties(int playerIndex) {
    for (int i = 0; i < 40; ++i) {
        Property* p = tiles[i].getProperty();
        if (p && p->getOwnerIndex() == playerIndex) {
            p->clearOwner();
        }
    }
}

void Board::setDisplayContext(const Player* players, int count, int turn, int activeIndex,
                             int d1, int d2, const std::string& lastAction,
                             const std::string& prompt) {
    playersDisplay = players;
    playerCountDisplay = count;
    currentTurnDisplay = turn;
    activePlayerIndexDisplay = activeIndex;
    lastDie1Display = d1;
    lastDie2Display = d2;
    lastActionDisplay = lastAction;
    promptDisplay = prompt;
}

static size_t getVisibleLength(const std::string& str) {
    size_t len = 0;
    bool inEscape = false;
    for (size_t i = 0; i < str.length(); ++i) {
        if (str[i] == '\033') {
            inEscape = true;
        } else if (inEscape) {
            if (str[i] == 'm') {
                inEscape = false;
            }
        } else {
            len++;
        }
    }
    return len;
}

static std::string padRight(const std::string& str, size_t len) {
    size_t vis = getVisibleLength(str);
    if (vis >= len) {
        return str;
    }
    return str + std::string(len - vis, ' ');
}

void Board::getCellContent(int tilePos, std::string& line1, std::string& line2, std::string& line3) const {
    const Tile& t = tiles[tilePos];
    std::string tileColor = Color::getTileColor(tilePos);
    if (!tileColor.empty()) {
        line1 = tileColor + padRight(t.getShortName(), 9) + Color::RESET;
    } else {
        line1 = padRight(t.getShortName(), 9);
    }

    int ownerIdx = -1;
    if (t.isPurchasable() && t.getProperty()) {
        ownerIdx = t.getProperty()->getOwnerIndex();
    }

    // Highlight owned properties on Line 2 with an owner-colored banner
    if (ownerIdx >= 0) {
        line2 = Color::getPlayerColor(ownerIdx) + "\033[7m" + padRight(t.getSpecialLabel(), 9) + Color::RESET;
    } else {
        line2 = padRight(t.getSpecialLabel(), 9);
    }

    // Line 3: Owner marker (only for purchasable tiles) + Occupant marker
    std::string ownerMarker = "  ";
    if (t.isPurchasable()) {
        if (ownerIdx >= 0) {
            ownerMarker = Color::getPlayerColor(ownerIdx) + "O" + std::to_string(ownerIdx + 1) + Color::RESET;
        } else {
            ownerMarker = Color::DIM + "O-" + Color::RESET;
        }
    }

    std::string occupantMarker = Color::DIM + "P-" + Color::RESET;
    if (playersDisplay && playerCountDisplay > 0) {
        std::string occ = "";
        for (int p = 0; p < playerCountDisplay; ++p) {
            if (playersDisplay[p].isActive() && playersDisplay[p].getPosition() == tilePos) {
                occ += Color::getPlayerColor(p) + std::to_string(p + 1) + Color::RESET;
            }
        }
        if (!occ.empty()) {
            occupantMarker = "P" + occ;
        }
    }

    line3 = padRight(ownerMarker + " " + occupantMarker, 9);
}

static void wrapTwoLines(const std::string& prefix, const std::string& text, size_t maxLen,
                         std::string& lineA, std::string& lineB) {
    size_t prefixLen = getVisibleLength(prefix);
    if (prefixLen >= maxLen) {
        lineA = padRight(prefix, maxLen);
        lineB = padRight("", maxLen);
        return;
    }

    size_t availFirst = maxLen - prefixLen;
    if (getVisibleLength(text) <= availFirst) {
        lineA = padRight(prefix + text, maxLen);
        lineB = padRight("", maxLen);
        return;
    }

    // Find break point at space
    size_t split = availFirst;
    while (split > 0 && text[split] != ' ') {
        split--;
    }
    if (split == 0) {
        split = availFirst; // no space found, split at boundary
    }

    std::string part1 = text.substr(0, split);
    size_t nextStart = split;
    while (nextStart < text.length() && text[nextStart] == ' ') {
        nextStart++;
    }
    std::string part2 = (nextStart < text.length()) ? text.substr(nextStart) : "";

    std::string indent(prefixLen, ' ');
    lineA = padRight(prefix + part1, maxLen);
    lineB = padRight(indent + part2, maxLen);
}

// Core stream insertion operator
std::ostream& operator<<(std::ostream& out, const Board& board) {
    const std::string topHBorder     = "\xE2\x94\x8C\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80"
                                       "\xE2\x94\xAC\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80"
                                       "\xE2\x94\xAC\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80"
                                       "\xE2\x94\xAC\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80"
                                       "\xE2\x94\xAC\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80"
                                       "\xE2\x94\xAC\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80"
                                       "\xE2\x94\xAC\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80"
                                       "\xE2\x94\xAC\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80"
                                       "\xE2\x94\xAC\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80"
                                       "\xE2\x94\xAC\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80"
                                       "\xE2\x94\xAC\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80"
                                       "\xE2\x94\x90\n";
    const std::string afterTopBorder = "\xE2\x94\x9C\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80"
                                       "\xE2\x94\xBC\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80"
                                       "\xE2\x94\xB4\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80"
                                       "\xE2\x94\xB4\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80"
                                       "\xE2\x94\xB4\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80"
                                       "\xE2\x94\xB4\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80"
                                       "\xE2\x94\xB4\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80"
                                       "\xE2\x94\xB4\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80"
                                       "\xE2\x94\xB4\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80"
                                       "\xE2\x94\xB4\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80"
                                       "\xE2\x94\xBC\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80"
                                       "\xE2\x94\xA4\n";
    const std::string beforeBotBorder= "\xE2\x94\x9C\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80"
                                       "\xE2\x94\xBC\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80"
                                       "\xE2\x94\xAC\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80"
                                       "\xE2\x94\xAC\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80"
                                       "\xE2\x94\xAC\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80"
                                       "\xE2\x94\xAC\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80"
                                       "\xE2\x94\xAC\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80"
                                       "\xE2\x94\xAC\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80"
                                       "\xE2\x94\xAC\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80"
                                       "\xE2\x94\xAC\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80"
                                       "\xE2\x94\xBC\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80"
                                       "\xE2\x94\xA4\n";
    const std::string botHBorder     = "\xE2\x94\x94\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80"
                                       "\xE2\x94\xB4\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80"
                                       "\xE2\x94\xB4\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80"
                                       "\xE2\x94\xB4\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80"
                                       "\xE2\x94\xB4\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80"
                                       "\xE2\x94\xB4\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80"
                                       "\xE2\x94\xB4\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80"
                                       "\xE2\x94\xB4\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80"
                                       "\xE2\x94\xB4\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80"
                                       "\xE2\x94\xB4\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80"
                                       "\xE2\x94\xB4\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80"
                                       "\xE2\x94\x98\n";
    const std::string sideHBorder    = "\xE2\x94\x9C\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80"
                                       "\xE2\x94\xA4                                                                                         "
                                       "\xE2\x94\x9C\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80\xE2\x94\x80"
                                       "\xE2\x94\xA4\n";
    const std::string vBar = "\xE2\x94\x82";

    // 1. Top border
    out << topHBorder;

    // 2. Top row tiles: 0 to 10
    std::string topL1[11], topL2[11], topL3[11];
    for (int col = 0; col < 11; ++col) {
        board.getCellContent(col, topL1[col], topL2[col], topL3[col]);
    }

    // Print 3 lines of top row
    out << vBar;
    for (int col = 0; col < 11; ++col) out << topL1[col] << vBar;
    out << "\n" << vBar;
    for (int col = 0; col < 11; ++col) out << topL2[col] << vBar;
    out << "\n" << vBar;
    for (int col = 0; col < 11; ++col) out << topL3[col] << vBar;
    out << "\n";

    // Border after top row
    out << afterTopBorder;

    // Build central status panel lines (27 lines, width 89 each)
    std::vector<std::string> centerLines(27, std::string(89, ' '));
    centerLines[0]  = padRight(Color::BOLD + "  MONOPOLY: GLOBAL EDITION" + Color::RESET, 89);
    centerLines[1]  = padRight(Color::DIM + "  C++ OOP END-SEM PROJECT | TERMINAL MODE" + Color::RESET, 89);
    centerLines[2]  = padRight(Color::DIM + "  -----------------------------------------------------------------------------------" + Color::RESET, 89);

    if (board.playersDisplay && board.playerCountDisplay > 0) {
        const Player& currP = board.playersDisplay[board.activePlayerIndexDisplay];
        std::ostringstream ssTurn;
        ssTurn << "  Turn: " << board.currentTurnDisplay << " | Current player: "
               << Color::getPlayerColor(board.activePlayerIndexDisplay)
               << "P" << (board.activePlayerIndexDisplay + 1) << " - " << currP.getName()
               << Color::RESET;
        centerLines[3] = padRight(ssTurn.str(), 89);

        std::ostringstream ssStatus;
        ssStatus << "  Cash: $" << currP.getCash() << " | Pos: "
                 << currP.getPosition() << " - " << board.getTile(currP.getPosition()).getFullName();
        if (currP.isInPrison()) {
            ssStatus << " [IN PRISON]";
        }
        centerLines[4] = padRight(ssStatus.str(), 89);

        std::ostringstream ssDice;
        ssDice << "  Last roll: " << board.lastDie1Display << " + " << board.lastDie2Display
               << " = " << (board.lastDie1Display + board.lastDie2Display);
        centerLines[5] = padRight(ssDice.str(), 89);

        wrapTwoLines("  Last action: ", board.lastActionDisplay, 89, centerLines[6], centerLines[7]);
    } else {
        centerLines[3] = padRight("  Welcome! Start a game to view live player metrics.", 89);
    }

    centerLines[9] = padRight(Color::BOLD + "  ACTIVE PLAYERS" + Color::RESET, 89);
    if (board.playersDisplay && board.playerCountDisplay > 0) {
        for (int p = 0; p < board.playerCountDisplay && p < 4; ++p) {
            const Player& pl = board.playersDisplay[p];
            std::ostringstream ssPl;
            ssPl << "  " << Color::getPlayerColor(p) << "P" << (p + 1) << ": " << pl.getName() << Color::RESET
                 << " | $" << pl.getCash()
                 << " | " << pl.getPosition() << " - " << board.getTile(pl.getPosition()).getFullName();
            if (!pl.isActive()) {
                ssPl << " [BANKRUPT]";
            } else if (pl.isInPrison()) {
                ssPl << " [PRISON]";
            }
            centerLines[10 + p] = padRight(ssPl.str(), 89);
        }
    }

    centerLines[15] = padRight(Color::BOLD + "  MARKER LEGEND" + Color::RESET, 89);
    std::string legendO = "  ";
    for (int p = 0; p < (board.playerCountDisplay > 0 ? board.playerCountDisplay : 4); ++p) {
        legendO += Color::getPlayerColor(p) + "O" + std::to_string(p + 1) + Color::RESET + " ";
    }
    legendO += "= Owned | " + Color::DIM + "O-" + Color::RESET + " = Unowned";
    centerLines[16] = padRight(legendO, 89);

    std::string legendP = "  ";
    for (int p = 0; p < (board.playerCountDisplay > 0 ? board.playerCountDisplay : 4); ++p) {
        legendP += Color::getPlayerColor(p) + "P" + std::to_string(p + 1) + Color::RESET + " ";
    }
    legendP += "= Occupants | " + Color::DIM + "P-" + Color::RESET + " = Empty";
    centerLines[17] = padRight(legendP, 89);

    if (!board.promptDisplay.empty()) {
        wrapTwoLines("  >> ", board.promptDisplay, 89, centerLines[20], centerLines[21]);
    }

    // 3. Nine side levels (rows 1 to 9)
    for (int lvl = 0; lvl < 9; ++lvl) {
        int leftPos = 39 - lvl;
        int rightPos = 11 + lvl;

        std::string leftL1, leftL2, leftL3;
        std::string rightL1, rightL2, rightL3;
        board.getCellContent(leftPos, leftL1, leftL2, leftL3);
        board.getCellContent(rightPos, rightL1, rightL2, rightL3);

        if (lvl > 0) {
            out << sideHBorder;
        }
        out << vBar << leftL1 << vBar << centerLines[lvl * 3 + 0] << vBar << rightL1 << vBar << "\n";
        out << vBar << leftL2 << vBar << centerLines[lvl * 3 + 1] << vBar << rightL2 << vBar << "\n";
        out << vBar << leftL3 << vBar << centerLines[lvl * 3 + 2] << vBar << rightL3 << vBar << "\n";
    }

    // Border before bottom row
    out << beforeBotBorder;

    // 4. Bottom row: 11 cells from left to right (positions 30 down to 20)
    std::string botL1[11], botL2[11], botL3[11];
    for (int col = 0; col < 11; ++col) {
        int tilePos = 30 - col;
        board.getCellContent(tilePos, botL1[col], botL2[col], botL3[col]);
    }

    out << vBar;
    for (int col = 0; col < 11; ++col) out << botL1[col] << vBar;
    out << "\n" << vBar;
    for (int col = 0; col < 11; ++col) out << botL2[col] << vBar;
    out << "\n" << vBar;
    for (int col = 0; col < 11; ++col) out << botL3[col] << vBar;
    out << "\n";

    // 5. Final bottom border
    out << botHBorder;

    return out;
}
