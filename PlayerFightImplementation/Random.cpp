//
// Created by Aleksei on 21.11.2025.
//

#include "Random.h"

int Random::rollRandom(int min, int max) {
    // Create a Mersenne Twister random number generator,
    // seeding it with a value from the system's random device.
    std::mt19937 gen(std::random_device{}());
    // Create a uniform integer distribution that produces numbers
    // ranging from the given 'min' value up to 12.
    std::uniform_int_distribution<int> dist(min, max);
    // Generate and return a random number using the distribution
    // and the generator.
    return dist(gen);
}
