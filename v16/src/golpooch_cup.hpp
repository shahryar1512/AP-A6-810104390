#pragma once
#include <map>
#include <string>

#include "individual_cup.hpp"

class GolpoochCup : public IndividualCup {
public:
    using IndividualCup::IndividualCup;

    std::string game() const override { return "golpooch"; }
    void setMoves(const std::string& player, int matchId, const std::string& hide,
                  const std::string& guess);

private:
    struct Moves {
        std::string hide = "LR";
        std::string guess = "LR";
    };

    Score scoreMatch(const Match& match, const Database& database,
                     const Tournament& tournament) const override;
    Moves movesOf(int matchId, const std::string& player) const;

    std::map<int, std::map<std::string, Moves>> moves_;
};
