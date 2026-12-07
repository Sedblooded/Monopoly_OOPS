#include "Dice.h"
#include <chrono>

Dice::Dice() : dist(1, 6), die1(1), die2(1) {
    // Seed using random_device combined with high-resolution clock
    std::random_device rd;
    unsigned seed = rd() ^ static_cast<unsigned>(std::chrono::high_resolution_clock::now().time_since_epoch().count());
    rng.seed(seed);
}

int Dice::roll() {
    die1 = dist(rng);
    die2 = dist(rng);
    return die1 + die2;
}

int Dice::getDie1() const {
    return die1;
}

int Dice::getDie2() const {
    return die2;
}

int Dice::getTotal() const {
    return die1 + die2;
}
