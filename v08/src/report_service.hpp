#pragma once
#include <map>
#include <optional>
#include <string>
#include <vector>

#include "database.hpp"

// Read-only queries. Each returns one string per output line.
class ReportService {
public:
    using Lines = std::vector<std::string>;

    explicit ReportService(Database& database) : database_(database) {}

    Lines tournaments(const User& viewer, bool onlyMine);
    Lines cups(int tournamentId);
    Lines teams(int tournamentId);
    Lines invitations(const std::string& player, int tournamentId);
    Lines participants(int cupId);
    Lines matches(int cupId);
    Lines result(int matchId);
    Lines standings(int cupId);
    Lines myMatches(const std::string& player, const std::optional<int>& tournamentId,
                    const std::optional<std::string>& status);

private:
    void addMatchesOf(const Cup& cup, const std::string& player,
                      const std::optional<std::string>& status,
                      std::map<int, std::string>& linesById) const;
    bool takesPart(const Tournament& tournament, const std::string& player);

    Database& database_;
};
