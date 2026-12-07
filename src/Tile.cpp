#include "Tile.h"

Tile::Tile()
    : position(0), fullName(""), shortName(""), type(TileType::START), specialLabel(""), property(nullptr) {}

Tile::Tile(int pos, const std::string& name, const std::string& sName, TileType t, const std::string& label, Property* prop)
    : position(pos), fullName(name), shortName(sName), type(t), specialLabel(label), property(prop) {}

int Tile::getPosition() const {
    return position;
}

std::string Tile::getFullName() const {
    return fullName;
}

std::string Tile::getShortName() const {
    return shortName;
}

TileType Tile::getType() const {
    return type;
}

std::string Tile::getSpecialLabel() const {
    return specialLabel;
}

bool Tile::isPurchasable() const {
    return property != nullptr;
}

Property* Tile::getProperty() const {
    return property;
}

void Tile::setProperty(Property* prop) {
    property = prop;
}
