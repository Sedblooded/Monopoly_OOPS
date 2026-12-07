#ifndef TILE_H
#define TILE_H

#include <string>
#include "Property.h"

enum class TileType {
    START,
    CITY,
    AIRPORT,
    UTILITY,
    TREASURE,
    SURPRISE,
    TAX_EARNINGS,
    TAX_PREMIUM,
    PRISON,
    VACATION,
    GO_TO_PRISON
};

class Tile {
private:
    int position;
    std::string fullName;
    std::string shortName;
    TileType type;
    std::string specialLabel;
    Property* property; // Points to the polymorphic property object owned by Board if purchasable

public:
    Tile();
    Tile(int pos, const std::string& name, const std::string& sName, TileType t, const std::string& label, Property* prop = nullptr);

    int getPosition() const;
    std::string getFullName() const;
    std::string getShortName() const;
    TileType getType() const;
    std::string getSpecialLabel() const;
    bool isPurchasable() const;

    Property* getProperty() const;
    void setProperty(Property* prop);
};

#endif // TILE_H
