#include "properties/UtilityProperties.h"

UtilityProperty::UtilityProperty()
    : Property() {}

UtilityProperty::UtilityProperty(const std::string& propName, const std::string& sName, int pos, int price)
    : Property(propName, sName, pos, price) {}

int UtilityProperty::calculateRent(int /*ownedAirportCount*/, int ownedUtilityCount, int diceTotal) const {
    if (ownedUtilityCount >= 2) {
        return 10 * diceTotal;
    }
    return 4 * diceTotal;
}

int UtilityProperty::getBaseRent() const {
    return 0;
}

PowerCompany::PowerCompany() : UtilityProperty("Power Company", "12 POWRCO", 12, 150) {}
WaterCompany::WaterCompany() : UtilityProperty("Water Company", "27 WTRCO", 27, 150) {}
