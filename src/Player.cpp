#include "Player.h"
#include <algorithm>
#include <iomanip>
#include <stdexcept>

Player::Player()
    : name("Anonymous"), cash(1500), position(0), active(true), inPrison(false), prisonTurnsSkipped(0) {}

Player::Player(const std::string& playerName)
    : name(playerName), cash(1500), position(0), active(true), inPrison(false), prisonTurnsSkipped(0) {}

Player::Player(const std::string& playerName, int startingCash)
    : name(playerName), cash(startingCash), position(0), active(true), inPrison(false), prisonTurnsSkipped(0) {
    if (startingCash < 0) {
        throw std::invalid_argument("Starting cash cannot be negative.");
    }
}

std::string Player::getName() const {
    return name;
}

int Player::getCash() const {
    return cash;
}

int Player::getPosition() const {
    return position;
}

bool Player::isActive() const {
    return active;
}

bool Player::isInPrison() const {
    return inPrison;
}

int Player::getPrisonTurnsSkipped() const {
    return prisonTurnsSkipped;
}

void Player::setName(const std::string& newName) {
    if (!newName.empty()) {
        name = newName;
    }
}

void Player::moveTo(int newPosition) {
    if (newPosition < 0 || newPosition >= 40) {
        throw std::out_of_range("Board position must be between 0 and 39.");
    }
    position = newPosition;
}

void Player::moveBy(int steps) {
    if (steps < 0) {
        throw std::invalid_argument("Steps to move cannot be negative.");
    }
    position = (position + steps) % 40;
}

bool Player::canAfford(int amount) const {
    return cash >= amount;
}

void Player::receive(int amount) {
    if (amount < 0) {
        throw std::invalid_argument("Cannot receive a negative cash amount.");
    }
    if (amount > 0) {
        cash += amount;
    }
}

bool Player::pay(int amount) {
    if (amount < 0) {
        throw std::invalid_argument("Cannot pay a negative cash amount.");
    }
    if (amount == 0) return true;
    if (cash >= amount) {
        cash -= amount;
        return true;
    }
    return false;
}

void Player::setInPrison(bool status) {
    inPrison = status;
    if (!status) {
        prisonTurnsSkipped = 0;
    }
}

void Player::incrementPrisonTurns() {
    prisonTurnsSkipped++;
}

void Player::resetPrisonStatus() {
    inPrison = false;
    prisonTurnsSkipped = 0;
}

void Player::setInactive() {
    active = false;
}

// Score & balance operator overloads
Player Player::operator+(int amount) const {
    Player copy = *this;
    if (amount > 0) {
        copy.cash += amount;
    }
    return copy;
}

Player Player::operator-(int amount) const {
    Player copy = *this;
    if (amount > 0) {
        copy.cash = std::max(0, copy.cash - amount);
    }
    return copy;
}

Player& Player::operator+=(int amount) {
    if (amount > 0) {
        cash += amount;
    }
    return *this;
}

Player& Player::operator-=(int amount) {
    if (amount > 0) {
        cash = std::max(0, cash - amount);
    }
    return *this;
}

bool Player::operator>(const Player& other) const {
    return cash > other.cash;
}

bool Player::operator<(const Player& other) const {
    return cash < other.cash;
}

bool Player::operator==(const Player& other) const {
    return cash == other.cash;
}

// Stream operators
std::ostream& operator<<(std::ostream& out, const Player& player) {
    out << player.name << " ($" << player.cash << ", Pos: " << player.position;
    if (!player.active) {
        out << ", BANKRUPT";
    } else if (player.inPrison) {
        out << ", IN PRISON";
    }
    out << ")";
    return out;
}

std::istream& operator>>(std::istream& in, Player& player) {
    std::string enteredName;
    if (std::getline(in >> std::ws, enteredName)) {
        player.setName(enteredName);
    }
    return in;
}
