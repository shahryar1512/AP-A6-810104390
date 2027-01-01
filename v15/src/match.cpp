#include "match.hpp"

#include <utility>

Match::Match(int id, int level, int position, std::string left, std::string right)
    : id_(id), level_(level), position_(position), left_(std::move(left)), right_(std::move(right)) {}

const Lineup* Match::lineup(int teamId) const {
    const auto found = lineups_.find(teamId);
    return found == lineups_.end() ? nullptr : &found->second;
}

void Match::setLineup(int teamId, Lineup lineup) { lineups_[teamId] = std::move(lineup); }

void Match::finish(Score score, const std::string& winner, const std::string& decision) {
    score_ = score;
    winner_ = winner;
    decision_ = decision;
    finished_ = true;
}
