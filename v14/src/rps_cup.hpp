#pragma once
#include "individual_cup.hpp"

class RpsCup : public IndividualCup {
public:
    using IndividualCup::IndividualCup;

    std::string game() const override { return "rps"; }

private:
    Score scoreMatch(const Match& match, const Database& database,
                     const Tournament& tournament) const override;
};
