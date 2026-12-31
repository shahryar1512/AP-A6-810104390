#include "tournament.hpp"

#include <utility>

std::string toString(TournamentState state) {
    switch (state) {
        case TournamentState::Registration: return "REGISTRATION";
        case TournamentState::Running: return "RUNNING";
        default: return "FINISHED";
    }
}

Tournament::Tournament(int id, std::string name) : id_(id), name_(std::move(name)) {}

const Strategy& Tournament::strategyOf(const std::string& player) const {
    const auto found = strategies_.find(player);
    return found == strategies_.end() ? defaultStrategy() : *found->second;
}

void Tournament::setStrategy(const std::string& player, std::unique_ptr<Strategy> strategy) {
    strategies_[player] = std::move(strategy);
}
