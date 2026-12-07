#include "Property.h"
#include <stdexcept>

Property::Property()
    : name(""), shortName(""), position(0), purchasePrice(0), ownerIndex(-1) {}

Property::Property(const std::string& propName, const std::string& sName, int pos, int price)
    : name(propName), shortName(sName), position(pos), purchasePrice(price), ownerIndex(-1) {
    if (pos < 0 || pos >= 40) {
        throw std::out_of_range("Property position must be between 0 and 39.");
    }
    if (price < 0) {
        throw std::invalid_argument("Property purchase price cannot be negative.");
    }
}

std::string Property::getName() const {
    return name;
}

std::string Property::getShortName() const {
    return shortName;
}

int Property::getPosition() const {
    return position;
}

int Property::getPurchasePrice() const {
    return purchasePrice;
}

int Property::getPrice() const {
    return purchasePrice;
}

int Property::getOwnerIndex() const {
    return ownerIndex;
}

bool Property::isOwned() const {
    return ownerIndex >= 0;
}

void Property::setOwnerIndex(int index) {
    if (index < -1 || index >= 4) {
        throw std::out_of_range("Owner index must be between -1 and 3.");
    }
    ownerIndex = index;
}

void Property::clearOwner() {
    ownerIndex = -1;
}
