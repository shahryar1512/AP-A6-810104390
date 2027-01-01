#include "sport_cups.hpp"

#include <algorithm>
#include <numeric>

namespace {
// Weights are listed as speed, strength, accuracy, stamina, experience.
constexpr Skills FOOTBALL_WEIGHTS{25, 15, 30, 20, 10};

int sum(const std::vector<int>& powers) {
    return std::accumulate(powers.begin(), powers.end(), 0);
}
}  // namespace

Skills FootballCup::skillWeights() const { return FOOTBALL_WEIGHTS; }

// 2A + 2B + S
int FootballCup::combinePowers(const std::vector<int>& powers) const {
    return sum(powers) + powers[0] + powers[1];
}
