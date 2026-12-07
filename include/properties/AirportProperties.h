#ifndef AIRPORT_PROPERTIES_H
#define AIRPORT_PROPERTIES_H

#include "Property.h"

class AirportProperty : public Property {
public:
    AirportProperty();
    AirportProperty(const std::string& propName, const std::string& sName, int pos, int price);

    int calculateRent(int ownedAirportCount, int ownedUtilityCount, int diceTotal) const override;
    int getBaseRent() const override;
};

#define DECLARE_AIRPORT_CLASS(ClassName) \
class ClassName : public AirportProperty { \
public: \
    ClassName(); \
};

DECLARE_AIRPORT_CLASS(TLVAirport)
DECLARE_AIRPORT_CLASS(MUCAirport)
DECLARE_AIRPORT_CLASS(CDGAirport)
DECLARE_AIRPORT_CLASS(JKFAirport)

#undef DECLARE_AIRPORT_CLASS

#endif // AIRPORT_PROPERTIES_H
