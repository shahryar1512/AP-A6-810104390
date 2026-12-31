#include "football_cup.hpp"

#include <algorithm>
#include <set>

#include "database.hpp"
#include "errors.hpp"
#include "text.hpp"

namespace {
// Participant keys of a team cup are team ids.
// Weights are listed as speed, strength, accuracy, stamina, experience.
constexpr Skills FOOTBALL_WEIGHTS{25, 15, 30, 20, 10};

int teamId(const std::string& key) { return std::stoi(key); }
}  // namespace

void FootballCup::enroll(Database& database, const std::string& player,
                     const std::optional<std::string>& teamArgument) {
    if (!teamArgument) throw BadRequest();
    const auto id = parsePositiveInt(*teamArgument);
    if (!id) throw BadRequest();

    Team& team = database.team(*id);
    if (team.captain() != player) throw PermissionDenied();
    if (team.tournamentId() != tournamentId() || team.capacity() != teamSize() ||
        team.members().size() != teamSize() || sharesMemberWithEntrant(database, team))
        throw BadRequest();

    addParticipant(std::to_string(team.id()));
    team.setRegistered(true);
}

std::string FootballCup::participantName(const Database& database, const std::string& key) const {
    return database.team(teamId(key)).name();
}

bool FootballCup::includesPlayer(const Database& database, const std::string& player) const {
    return std::any_of(participants().begin(), participants().end(), [&](const std::string& key) {
        return database.team(teamId(key)).hasMember(player);
    });
}

void FootballCup::setLineup(Database& database, Match& match, const std::string& captain,
                        const Lineup& lineup) {
    const Team* ownTeam = nullptr;
    for (const std::string& key : {match.left(), match.right()}) {
        const Team& team = database.team(teamId(key));
        if (team.captain() == captain) ownTeam = &team;
    }
    if (!ownTeam) throw PermissionDenied();

    const std::set<std::string> distinct(lineup.begin(), lineup.end());
    const bool allMembers =
        std::all_of(lineup.begin(), lineup.end(),
                    [ownTeam](const std::string& name) { return ownTeam->hasMember(name); });
    if (match.isFinished() || lineup.size() != teamSize() || distinct.size() != teamSize() ||
        !allMembers)
        throw BadRequest();

    match.setLineup(ownTeam->id(), lineup);
}

Score FootballCup::scoreMatch(const Match& match, const Database& database,
                          const Tournament&) const {
    return {teamScore(match, database, match.left()), teamScore(match, database, match.right())};
}

int FootballCup::teamScore(const Match& match, const Database& database,
                       const std::string& key) const {
    const Team& team = database.team(teamId(key));
    const Lineup* saved = match.lineup(team.id());
    // By default the lexicographically last member is the substitute.
    const Lineup lineup = saved ? *saved : team.sortedMembers();

    // Starters count twice and the substitute, listed last, once.
    int score = 0;
    for (std::size_t i = 0; i < lineup.size(); ++i) {
        const int weight = i + 1 < lineup.size() ? 2 : 1;
        score += weight * database.user(lineup[i]).power(FOOTBALL_WEIGHTS);
    }
    return score;
}

std::optional<Cup::TieBreak> FootballCup::breakTie(const Match& match,
                                               const Database& database) const {
    const auto captainPower = [&](const std::string& key) {
        const Team& team = database.team(teamId(key));
        return database.user(team.captain()).power(FOOTBALL_WEIGHTS);
    };
    const int left = captainPower(match.left());
    const int right = captainPower(match.right());
    if (left == right) return std::nullopt;
    return TieBreak{left > right ? match.left() : match.right(), decision::CAPTAIN};
}

void FootballCup::onDropped(Database& database, const std::string& key) {
    bool registeredElsewhere = false;
    for (const int cupId : database.tournament(tournamentId()).cupIds()) {
        const Cup& other = database.cup(cupId);
        if (&other != this && other.teamSize() > 0 && other.hasParticipant(key))
            registeredElsewhere = true;
    }
    database.team(teamId(key)).setRegistered(registeredElsewhere);
}

bool FootballCup::sharesMemberWithEntrant(const Database& database, const Team& candidate) const {
    return std::any_of(candidate.members().begin(), candidate.members().end(),
                       [&](const std::string& member) { return includesPlayer(database, member); });
}
