#ifndef PLAYER_H
#define PLAYER_H

#include <iostream>
#include <string>

class Player {
private:
    std::string name;
    int cash;
    int position;
    bool active;
    bool inPrison;
    int prisonTurnsSkipped;

public:
    // Constructors
    Player();
    explicit Player(const std::string& playerName);
    Player(const std::string& playerName, int startingCash);

    // Getters
    std::string getName() const;
    int getCash() const;
    int getPosition() const;
    bool isActive() const;
    bool isInPrison() const;
    int getPrisonTurnsSkipped() const;

    // Setters / State modifiers
    void setName(const std::string& newName);
    void moveTo(int newPosition);
    void moveBy(int steps);
    bool canAfford(int amount) const;
    void receive(int amount);
    bool pay(int amount);
    void setInPrison(bool status);
    void incrementPrisonTurns();
    void resetPrisonStatus();
    void setInactive();

    // Overloaded score & balance operators
    Player operator+(int amount) const;
    Player operator-(int amount) const;
    Player& operator+=(int amount);
    Player& operator-=(int amount);

    bool operator>(const Player& other) const;
    bool operator<(const Player& other) const;
    bool operator==(const Player& other) const;

    // Stream operators
    friend std::ostream& operator<<(std::ostream& out, const Player& player);
    friend std::istream& operator>>(std::istream& in, Player& player);
};

#endif // PLAYER_H
