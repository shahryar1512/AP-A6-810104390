#pragma once
#include <string>

#include "database.hpp"

// Admin actions and in-tournament player choices.
class TournamentService {
public:
    explicit TournamentService(Database& database) : database_(database) {}

    void create(const std::string& name, const std::string& football, const std::string& rps);
    void start(int tournamentId);
    void startMatch(int matchId);
    void setStrategy(const std::string& player, int tournamentId, const std::string& name,
                     const std::string& moves);
    void setLineup(const std::string& captain, int matchId, const Lineup& lineup);

private:
    template <typename CupType>
    void addCup(Tournament& tournament, const std::string& choice);
    void finishIfComplete(Tournament& tournament);
    Cup* findRpsCup(const Tournament& tournament);

    Database& database_;
};
