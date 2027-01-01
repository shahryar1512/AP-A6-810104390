#include "sport_cups.hpp"

#include <algorithm>
#include <numeric>

namespace {
// Weights are listed as speed, strength, accuracy, stamina, experience.
constexpr Skills FOOTBALL_WEIGHTS{25, 15, 30, 20, 10};
constexpr Skills BASKETBALL_WEIGHTS{20, 15, 40, 10, 15};
constexpr Skills VOLLEYBALL_WEIGHTS{15, 30, 15, 25, 15};

int sum(const std::vector<int>& powers) {
    return std::accumulate(powers.begin(), powers.end(), 0);
}
}  // namespace

Skills FootballCup::skillWeights() const { return FOOTBALL_WEIGHTS; }

// 2A + 2B + S
int FootballCup::combinePowers(const std::vector<int>& powers) const {
    return sum(powers) + powers[0] + powers[1];
}

Skills BasketballCup::skillWeights() const { return BASKETBALL_WEIGHTS; }

// A + B + S + 2 max(A, B)
int BasketballCup::combinePowers(const std::vector<int>& powers) const {
    return sum(powers) + 2 * std::max(powers[0], powers[1]);
}

Skills VolleyballCup::skillWeights() const { return VOLLEYBALL_WEIGHTS; }

// A + B + C + S + min(A, B, C)
int VolleyballCup::combinePowers(const std::vector<int>& powers) const {
    return sum(powers) + std::min({powers[0], powers[1], powers[2]});
}
