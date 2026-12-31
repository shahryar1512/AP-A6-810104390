#include "rps_cup.hpp"

#include "errors.hpp"
#include "tournament.hpp"

void RpsCup::enroll(Database&, const std::string& player, const std::optional<std::string>&) {
    if (hasParticipant(player)) throw BadRequest();
    addParticipant(player);
}

bool RpsCup::includesPlayer(const Database&, const std::string& player) const {
    return hasParticipant(player);
}

Score RpsCup::scoreMatch(const Match& match, const Database&, const Tournament& tournament) const {
    const Strategy& left = tournament.strategyOf(match.left());
    const Strategy& right = tournament.strategyOf(match.right());
    Score score;
    char leftPrevious = '\0';
    char rightPrevious = '\0';
    for (int round = 0; round < Strategy::ROUNDS; ++round) {
        const char leftMove = left.move(round, rightPrevious);
        const char rightMove = right.move(round, leftPrevious);
        if (beats(leftMove, rightMove)) ++score.left;
        if (beats(rightMove, leftMove)) ++score.right;
        leftPrevious = leftMove;
        rightPrevious = rightMove;
    }
    return score;
}
