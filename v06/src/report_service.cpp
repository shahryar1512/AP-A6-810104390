#include "report_service.hpp"

#include <algorithm>
#include <tuple>

#include "errors.hpp"
#include "text.hpp"

namespace {
const std::string FIELD_SEPARATOR = " ";
const std::string LIST_SEPARATOR = ",";
const std::string MISSING = "-";

std::string row(const std::vector<std::string>& fields) {
    return join(fields, FIELD_SEPARATOR);
}

bool bracketOrder(const Match& first, const Match& second) {
    return std::make_tuple(first.level(), first.position()) <
           std::make_tuple(second.level(), second.position());
}

std::string stateName(const Match& match) { return match.isFinished() ? "FINISHED" : "PENDING"; }

}  // namespace

ReportService::Lines ReportService::tournaments(const User& viewer, bool onlyMine) {
    Lines lines;
    for (const auto& [id, tournament] : database_.tournaments()) {
        if (onlyMine && viewer.role() == Role::Player && !takesPart(tournament, viewer.name()))
            continue;

        std::vector<std::string> games;
        for (const int cupId : tournament.cupIds())
            games.push_back(database_.cup(cupId).game());

        lines.push_back(row({std::to_string(id), tournament.name(), toString(tournament.state()),
                             join(games, LIST_SEPARATOR)}));
    }
    return lines;
}

ReportService::Lines ReportService::cups(int tournamentId) {
    Lines lines;
    for (const int cupId : database_.tournament(tournamentId).cupIds()) {
        const Cup& cup = database_.cup(cupId);
        lines.push_back(row({std::to_string(cupId), cup.game(), toString(cup.state()),
                             std::to_string(cup.participants().size()),
                             cup.champion().empty() ? MISSING : cup.champion()}));
    }
    return lines;
}

ReportService::Lines ReportService::teams(int tournamentId) {
    database_.tournament(tournamentId);
    Lines lines;
    for (const auto& [id, team] : database_.teams()) {
        if (team.tournamentId() != tournamentId) continue;
        lines.push_back(row({std::to_string(id), team.name(), team.captain(),
                             join(team.sortedMembers(), LIST_SEPARATOR),
                             team.isRegistered() ? "yes" : "no"}));
    }
    return lines;
}

ReportService::Lines ReportService::invitations(const std::string& player, int tournamentId) {
    database_.tournament(tournamentId);
    Lines lines;
    for (const auto& [id, invitation] : database_.invitations()) {
        if (invitation.tournamentId() != tournamentId || invitation.user() != player ||
            !invitation.isPending())
            continue;
        const Team& team = database_.team(invitation.teamId());
        lines.push_back(row({std::to_string(id), std::to_string(team.id()), team.name(),
                             team.captain(), "PENDING"}));
    }
    return lines;
}

ReportService::Lines ReportService::participants(int cupId) {
    const Cup& cup = database_.cup(cupId);
    Lines lines;
    for (std::size_t i = 0; i < cup.participants().size(); ++i) {
        lines.push_back(row({std::to_string(i + 1),
                             cup.participantName(database_, cup.participants()[i])}));
    }
    return lines;
}

ReportService::Lines ReportService::matches(int cupId) {
    auto matches = database_.cup(cupId).matches();
    std::sort(matches.begin(), matches.end(), bracketOrder);
    Lines lines;
    for (const auto& match : matches) {
        lines.push_back(row({std::to_string(match.id()), std::to_string(match.level()),
                             std::to_string(match.position()), match.left(), match.right(),
                             stateName(match)}));
    }
    return lines;
}

ReportService::Lines ReportService::result(int matchId) {
    const Match& match = database_.match(matchId).match;
    if (!match.isFinished()) return {};
    return {row({std::to_string(match.id()), std::to_string(match.score().left),
                 std::to_string(match.score().right), match.winner(), match.decision()})};
}

bool ReportService::takesPart(const Tournament& tournament, const std::string& player) {
    for (const int cupId : tournament.cupIds()) {
        if (database_.cup(cupId).includesPlayer(database_, player)) return true;
    }
    return false;
}

ReportService::Lines ReportService::standings(int cupId) {
    const Cup& cup = database_.cup(cupId);
    if (!cup.isLeague()) throw BadRequest();
    if (cup.state() == CupState::Pending || cup.state() == CupState::Skipped) return {};

    Lines lines;
    int rank = 1;
    for (const Standing& item : cup.standings()) {
        lines.push_back(row({std::to_string(rank++), item.participant,
                             std::to_string(item.played()), std::to_string(item.wins),
                             std::to_string(item.draws), std::to_string(item.losses),
                             std::to_string(item.diff), std::to_string(item.points())}));
    }
    return lines;
}
