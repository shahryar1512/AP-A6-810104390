#pragma once
#include <string>
#include <vector>

#include "team_cup.hpp"

class FootballCup : public TeamCup {
public:
    using TeamCup::TeamCup;
    std::string game() const override { return "football"; }
    std::size_t teamSize() const override { return 3; }

private:
    Skills skillWeights() const override;
    int combinePowers(const std::vector<int>& powers) const override;
};

class BasketballCup : public TeamCup {
public:
    using TeamCup::TeamCup;
    std::string game() const override { return "basketball"; }
    std::size_t teamSize() const override { return 3; }

private:
    Skills skillWeights() const override;
    int combinePowers(const std::vector<int>& powers) const override;
};

class VolleyballCup : public TeamCup {
public:
    using TeamCup::TeamCup;
    std::string game() const override { return "volleyball"; }
    std::size_t teamSize() const override { return 4; }

private:
    Skills skillWeights() const override;
    int combinePowers(const std::vector<int>& powers) const override;
};
