#ifndef DICE_H
#define DICE_H

#include <random>

class Dice {
private:
    std::mt19937 rng;
    std::uniform_int_distribution<int> dist;
    int die1;
    int die2;

public:
    Dice();

    int roll();
    int getDie1() const;
    int getDie2() const;
    int getTotal() const;
};

#endif // DICE_H
