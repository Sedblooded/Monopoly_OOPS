#ifndef PROPERTY_H
#define PROPERTY_H

#include <string>

class Property {
private:
    std::string name;
    std::string shortName;
    int position;
    int purchasePrice;
    int ownerIndex; // -1 for unowned, 0..3 for players

public:
    Property();
    Property(const std::string& propName, const std::string& sName, int pos, int price);
    virtual ~Property() = default;

    // Getters
    std::string getName() const;
    std::string getShortName() const;
    int getPosition() const;
    int getPurchasePrice() const;
    int getPrice() const;
    int getOwnerIndex() const;
    bool isOwned() const;

    // Ownership management
    void setOwnerIndex(int index);
    void clearOwner();

    // Pure virtual rent calculation (runtime polymorphism)
    virtual int calculateRent(int ownedAirportCount, int ownedUtilityCount, int diceTotal) const = 0;
    virtual int getBaseRent() const = 0;
};

#endif // PROPERTY_H
