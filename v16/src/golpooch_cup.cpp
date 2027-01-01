#include "golpooch_cup.hpp"

#include "errors.hpp"

namespace {
constexpr int ROUNDS = 4;
constexpr std::size_t TURNS_PER_ROLE = ROUNDS / 2;

bool areValidHands(const std::string& hands) {
    return hands.size() == TURNS_PER_ROLE && hands.find_first_not_of("LR") == std::string::npos;
}
}  // namespace

void GolpoochCup::setMoves(const std::string& player, int matchId, const std::string& hide,
                           const std::string& guess) {
    const Match* match = findMatch(matchId);
    if (!match) throw NotFound();
    if (!match->involves(player)) throw PermissionDenied();
    if (match->isFinished() || !areValidHands(hide) || !areValidHands(guess)) throw BadRequest();

    moves_[matchId][player] = {hide, guess};
}

GolpoochCup::Moves GolpoochCup::movesOf(int matchId, const std::string& player) const {
    const auto matchMoves = moves_.find(matchId);
    if (matchMoves == moves_.end()) return Moves{};
    const auto found = matchMoves->second.find(player);
    return found == matchMoves->second.end() ? Moves{} : found->second;
}

Score GolpoochCup::scoreMatch(const Match& match, const Database&, const Tournament&) const {
    const Moves left = movesOf(match.id(), match.left());
    const Moves right = movesOf(match.id(), match.right());
    Score score;

    // The left side hides in the first and third rounds, the right side in the others.
    for (int round = 0; round < ROUNDS; ++round) {
        const bool leftHides = round % 2 == 0;
        const Moves& hider = leftHides ? left : right;
        const Moves& guesser = leftHides ? right : left;
        const std::size_t turn = round / 2;

        const bool guessedRight = hider.hide[turn] == guesser.guess[turn];
        const bool leftScores = guessedRight != leftHides;
        ++(leftScores ? score.left : score.right);
    }
    return score;
}
