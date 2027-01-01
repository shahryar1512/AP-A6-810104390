#include "strategy.hpp"

#include <utility>

#include "errors.hpp"

namespace {
constexpr char ROCK = 'R';
constexpr char PAPER = 'P';
constexpr char SCISSORS = 'S';
constexpr const char* VALID_MOVES = "RPS";
constexpr const char* ROCK_N_ROLL_MOVES = "RPSRP";

char counterOf(char move) {
    if (move == ROCK) return PAPER;
    if (move == PAPER) return SCISSORS;
    return ROCK;
}

std::unique_ptr<Strategy> repeat(char move) {
    return std::make_unique<SequenceStrategy>(std::string(Strategy::ROUNDS, move));
}
}  // namespace

SequenceStrategy::SequenceStrategy(std::string moves) : moves_(std::move(moves)) {}

char SequenceStrategy::move(int round, char) const { return moves_.at(round); }

char CounterStrategy::move(int round, char opponentPrevious) const {
    return round == 0 ? ROCK : counterOf(opponentPrevious);
}

std::unique_ptr<Strategy> makeStrategy(const std::string& name, const std::string& moves) {
    if (name == "ROCK_N_ROLL") return std::make_unique<SequenceStrategy>(ROCK_N_ROLL_MOVES);
    if (name == "ALWAYS_ROCK") return repeat(ROCK);
    if (name == "ALWAYS_PAPER") return repeat(PAPER);
    if (name == "ALWAYS_SCISSORS") return repeat(SCISSORS);
    if (name == "COUNTER") return std::make_unique<CounterStrategy>();
    const bool validCustom =
        moves.size() == Strategy::ROUNDS && moves.find_first_not_of(VALID_MOVES) == std::string::npos;
    if (name == "CUSTOM" && validCustom) return std::make_unique<SequenceStrategy>(moves);
    throw BadRequest();
}

const Strategy& defaultStrategy() {
    static const SequenceStrategy strategy(ROCK_N_ROLL_MOVES);
    return strategy;
}

bool beats(char move, char other) { return move == counterOf(other); }
