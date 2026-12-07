#include "properties/AirportProperties.h"

AirportProperty::AirportProperty()
    : Property() {}

AirportProperty::AirportProperty(const std::string& propName, const std::string& sName, int pos, int price)
    : Property(propName, sName, pos, price) {}

int AirportProperty::calculateRent(int ownedAirportCount, int /*ownedUtilityCount*/, int /*diceTotal*/) const {
    switch (ownedAirportCount) {
        case 1: return 25;
        case 2: return 50;
        case 3: return 100;
        case 4: return 200;
        default: return (ownedAirportCount > 4) ? 200 : 25;
    }
}

int AirportProperty::getBaseRent() const {
    return 25;
}

TLVAirport::TLVAirport() : AirportProperty("TLV Airport", "05 TLVAIR", 5, 200) {}
MUCAirport::MUCAirport() : AirportProperty("MUC Airport", "15 MUCAIR", 15, 200) {}
CDGAirport::CDGAirport() : AirportProperty("CDG Airport", "25 CDGAIR", 25, 200) {}
JKFAirport::JKFAirport() : AirportProperty("JFK Airport", "35 JKFAIR", 35, 200) {}
