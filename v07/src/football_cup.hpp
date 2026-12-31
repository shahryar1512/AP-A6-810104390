#pragma once
#include <string>
#include <vector>

#include "cup.hpp"

class Team;

class FootballCup : public Cup {
public:
    using Cup::Cup;

    std::string game() const override { return "football"; }
    std::size_t teamSize() const override { return 3; }
    void enroll(Database& database, const std::string& player,
                const std::optional<std::string>& teamArgument) override;
    std::string participantName(const Database& database, const std::string& key) const override;
    bool isSideOf(const Database& database, const std::string& key,
                  const std::string& player) const override;
    void setLineup(Database& database, Match& match, const std::string& captain,
                   const Lineup& lineup) override;

private:
    Score scoreMatch(const Match& match, const Database& database,
                     const Tournament& tournament) const override;
    std::optional<TieBreak> breakTie(const Match& match, const Database& database) const override;
    void onDropped(Database& database, const std::string& key) override;

    int teamScore(const Match& match, const Database& database, const std::string& key) const;
    bool sharesMemberWithEntrant(const Database& database, const Team& candidate) const;
};
