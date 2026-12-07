#ifndef BOARD_H
#define BOARD_H

#include <iostream>
#include <string>
#include <vector>
#include "Tile.h"
#include "Player.h"
#include "properties/CityProperties.h"
#include "properties/AirportProperties.h"
#include "properties/UtilityProperties.h"

class Board {
private:
    // 22 Named City Property Objects
    Salvador citySalvador;
    Rio cityRio;
    TelAviv cityTelAviv;
    Haifa cityHaifa;
    Jerusalem cityJerusalem;
    Venice cityVenice;
    Milan cityMilan;
    Rome cityRome;
    Frankfurt cityFrankfurt;
    Munich cityMunich;
    Berlin cityBerlin;
    Shenzhen cityShenzhen;
    Beijing cityBeijing;
    Shanghai cityShanghai;
    Lyon cityLyon;
    Toulouse cityToulouse;
    Paris cityParis;
    Liverpool cityLiverpool;
    Manchester cityManchester;
    London cityLondon;
    SanFrancisco citySanFrancisco;
    NewYork cityNewYork;

    // 4 Named Airport Property Objects
    TLVAirport airportTLV;
    MUCAirport airportMUC;
    CDGAirport airportCDG;
    JKFAirport airportJFK;

    // 2 Named Utility Property Objects
    PowerCompany utilityPower;
    WaterCompany utilityWater;

    // 40 Board Tiles
    Tile tiles[40];

    // Non-owning display context
    const Player* playersDisplay;
    int playerCountDisplay;
    int currentTurnDisplay;
    int activePlayerIndexDisplay;
    int lastDie1Display;
    int lastDie2Display;
    std::string lastActionDisplay;
    std::string promptDisplay;

    void initializeTiles();
    void getCellContent(int tilePos, std::string& line1, std::string& line2, std::string& line3) const;

public:
    Board();

    // Accessors
    Tile& getTile(int position);
    const Tile& getTile(int position) const;
    Property* getPropertyAt(int position);
    const Property* getPropertyAt(int position) const;

    // Helper counts for rent calculations
    int getOwnedAirportsCount(int playerIndex) const;
    int getOwnedUtilitiesCount(int playerIndex) const;
    void clearPlayerProperties(int playerIndex);

    // Display context updates
    void setDisplayContext(const Player* players, int count, int turn, int activeIndex,
                           int d1, int d2, const std::string& lastAction,
                           const std::string& prompt = "");

    // Core stream insertion operator
    friend std::ostream& operator<<(std::ostream& out, const Board& board);
};

#endif // BOARD_H
