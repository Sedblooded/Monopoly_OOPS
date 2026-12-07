#ifndef UTILITY_PROPERTIES_H
#define UTILITY_PROPERTIES_H

#include "Property.h"

class UtilityProperty : public Property {
public:
    UtilityProperty();
    UtilityProperty(const std::string& propName, const std::string& sName, int pos, int price);

    int calculateRent(int ownedAirportCount, int ownedUtilityCount, int diceTotal) const override;
    int getBaseRent() const override;
};

#define DECLARE_UTILITY_CLASS(ClassName) \
class ClassName : public UtilityProperty { \
public: \
    ClassName(); \
};

DECLARE_UTILITY_CLASS(PowerCompany)
DECLARE_UTILITY_CLASS(WaterCompany)

#undef DECLARE_UTILITY_CLASS

#endif // UTILITY_PROPERTIES_H
