#pragma once
#include <map>
#include <memory>
#include <string>
#include <vector>

#include "strategy.hpp"

enum class TournamentState { Registration, Running, Finished };

std::string toString(TournamentState state);

class Tournament {
public:
    Tournament(int id, std::string name);

    int id() const { return id_; }
    const std::string& name() const { return name_; }
    TournamentState state() const { return state_; }
    bool isInRegistration() const { return state_ == TournamentState::Registration; }
    // Ordered by cup id: football first, then RPS.
    const std::vector<int>& cupIds() const { return cupIds_; }
    const Strategy& strategyOf(const std::string& player) const;

    void addCup(int cupId) { cupIds_.push_back(cupId); }
    void setState(TournamentState state) { state_ = state; }
    void setStrategy(const std::string& player, std::unique_ptr<Strategy> strategy);

private:
    int id_;
    std::string name_;
    TournamentState state_ = TournamentState::Registration;
    std::vector<int> cupIds_;
    std::map<std::string, std::unique_ptr<Strategy>> strategies_;
};
