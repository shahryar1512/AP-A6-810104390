#pragma once
#include <string>

#include "database.hpp"

// The value given for each game: "0" disabled, "1" knockout, "2" league.
struct GameChoices {
    std::string football;
    std::string rps;
    std::string basketball;
    std::string volleyball;
    std::string golpooch;
};

// Admin actions and in-tournament player choices.
class TournamentService {
public:
    explicit TournamentService(Database& database) : database_(database) {}

    void create(const std::string& name, const GameChoices& choices);
    void start(int tournamentId);
    void startMatch(int matchId);
    void setStrategy(const std::string& player, int tournamentId, const std::string& name,
                     const std::string& moves);
    void setGolpoochStrategy(const std::string& player, int matchId, const std::string& hide,
                             const std::string& guess);
    void setLineup(const std::string& captain, int matchId, const Lineup& lineup);

private:
    template <typename CupType>
    void addCup(Tournament& tournament, const std::string& choice);
    void finishIfComplete(Tournament& tournament);
    Cup* findRpsCup(const Tournament& tournament);

    Database& database_;
};
