#include "properties/CityProperties.h"

CityProperty::CityProperty()
    : Property() {}

CityProperty::CityProperty(const std::string& propName, const std::string& sName, int pos, int price)
    : Property(propName, sName, pos, price) {}

int CityProperty::calculateRent(int /*ownedAirportCount*/, int /*ownedUtilityCount*/, int /*diceTotal*/) const {
    return getPurchasePrice() / 5; // 20% of purchase price
}

int CityProperty::getBaseRent() const {
    return getPurchasePrice() / 5;
}

Salvador::Salvador() : CityProperty("Salvador", "01 SALV.", 1, 60) {}
Rio::Rio() : CityProperty("Rio", "03 RIO", 3, 60) {}
TelAviv::TelAviv() : CityProperty("Tel Aviv", "06 TELAV", 6, 100) {}
Haifa::Haifa() : CityProperty("Haifa", "07 HAIFA", 7, 110) {}
Jerusalem::Jerusalem() : CityProperty("Jerusalem", "09 JERUS.", 9, 120) {}
Venice::Venice() : CityProperty("Venice", "11 VENICE", 11, 130) {}
Milan::Milan() : CityProperty("Milan", "13 MILAN", 13, 140) {}
Rome::Rome() : CityProperty("Rome", "14 ROME", 14, 160) {}
Frankfurt::Frankfurt() : CityProperty("Frankfurt", "16 FRANKF", 16, 180) {}
Munich::Munich() : CityProperty("Munich", "18 MUNICH", 18, 190) {}
Berlin::Berlin() : CityProperty("Berlin", "19 BERLIN", 19, 200) {}
Shenzhen::Shenzhen() : CityProperty("Shenzhen", "21 SHENZH", 21, 210) {}
Beijing::Beijing() : CityProperty("Beijing", "23 BEIJNG", 23, 220) {}
Shanghai::Shanghai() : CityProperty("Shanghai", "24 SHANGH", 24, 240) {}
Lyon::Lyon() : CityProperty("Lyon", "26 LYON", 26, 260) {}
Toulouse::Toulouse() : CityProperty("Toulouse", "28 TOUL.", 28, 270) {}
Paris::Paris() : CityProperty("Paris", "29 PARIS", 29, 280) {}
Liverpool::Liverpool() : CityProperty("Liverpool", "31 LIVERP", 31, 290) {}
Manchester::Manchester() : CityProperty("Manchester", "32 MANCHE", 32, 300) {}
London::London() : CityProperty("London", "34 LONDON", 34, 320) {}
SanFrancisco::SanFrancisco() : CityProperty("San Francisco", "37 SANFR", 37, 360) {}
NewYork::NewYork() : CityProperty("New York", "39 NEWYRK", 39, 400) {}
