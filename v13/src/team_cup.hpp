#pragma once
#include <string>
#include <vector>

#include "cup.hpp"
#include "user.hpp"

class Team;

// Rules shared by football, basketball and volleyball.
class TeamCup : public Cup {
public:
    using Cup::Cup;

    void enroll(Database& database, const std::string& player,
                const std::optional<std::string>& teamArgument) override;
    std::string participantName(const Database& database, const std::string& key) const override;
    bool isSideOf(const Database& database, const std::string& key,
                  const std::string& player) const override;
    void setLineup(Database& database, Match& match, const std::string& captain,
                   const Lineup& lineup) override;

private:
    virtual Skills skillWeights() const = 0;
    // Powers are in lineup order: the starters followed by the substitute.
    virtual int combinePowers(const std::vector<int>& powers) const = 0;

    Score scoreMatch(const Match& match, const Database& database,
                     const Tournament& tournament) const override;
    std::optional<TieBreak> breakTie(const Match& match, const Database& database) const override;
    void onDropped(Database& database, const std::string& key) override;

    int teamScore(const Match& match, const Database& database, const std::string& key) const;
    bool sharesMemberWithEntrant(const Database& database, const Team& candidate) const;
};
