#ifndef CITY_PROPERTIES_H
#define CITY_PROPERTIES_H

#include "Property.h"

class CityProperty : public Property {
public:
    CityProperty();
    CityProperty(const std::string& propName, const std::string& sName, int pos, int price);

    int calculateRent(int ownedAirportCount, int ownedUtilityCount, int diceTotal) const override;
    int getBaseRent() const override;
};

#define DECLARE_CITY_CLASS(ClassName) \
class ClassName : public CityProperty { \
public: \
    ClassName(); \
};

DECLARE_CITY_CLASS(Salvador)
DECLARE_CITY_CLASS(Rio)
DECLARE_CITY_CLASS(TelAviv)
DECLARE_CITY_CLASS(Haifa)
DECLARE_CITY_CLASS(Jerusalem)
DECLARE_CITY_CLASS(Venice)
DECLARE_CITY_CLASS(Milan)
DECLARE_CITY_CLASS(Rome)
DECLARE_CITY_CLASS(Frankfurt)
DECLARE_CITY_CLASS(Munich)
DECLARE_CITY_CLASS(Berlin)
DECLARE_CITY_CLASS(Shenzhen)
DECLARE_CITY_CLASS(Beijing)
DECLARE_CITY_CLASS(Shanghai)
DECLARE_CITY_CLASS(Lyon)
DECLARE_CITY_CLASS(Toulouse)
DECLARE_CITY_CLASS(Paris)
DECLARE_CITY_CLASS(Liverpool)
DECLARE_CITY_CLASS(Manchester)
DECLARE_CITY_CLASS(London)
DECLARE_CITY_CLASS(SanFrancisco)
DECLARE_CITY_CLASS(NewYork)

#undef DECLARE_CITY_CLASS

#endif // CITY_PROPERTIES_H
