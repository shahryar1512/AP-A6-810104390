#include "database.hpp"

#include <utility>

#include "errors.hpp"

namespace {
template <typename Map>
auto& require(Map& items, const typename Map::key_type& key) {
    const auto found = items.find(key);
    if (found == items.end()) throw NotFound();
    return found->second;
}
}  // namespace

Database::Database(UserMap users) : users_(std::move(users)) {}

const User& Database::user(const std::string& name) const { return require(users_, name); }
Tournament& Database::tournament(int id) { return require(tournaments_, id); }
Team& Database::team(int id) { return require(teams_, id); }
const Team& Database::team(int id) const { return require(teams_, id); }
Invitation& Database::invitation(int id) { return require(invitations_, id); }
Cup& Database::cup(int id) { return *require(cups_, id); }

MatchLocation Database::match(int id) {
    for (auto& [cupId, cup] : cups_)
        if (Match* found = cup->findMatch(id)) return {*cup, *found};
    throw NotFound();
}

void Database::add(Tournament tournament) {
    const int id = tournament.id();
    tournaments_.emplace(id, std::move(tournament));
}

void Database::add(Team team) {
    const int id = team.id();
    teams_.emplace(id, std::move(team));
}

void Database::add(Invitation invitation) {
    const int id = invitation.id();
    invitations_.emplace(id, std::move(invitation));
}

void Database::add(std::unique_ptr<Cup> cup) {
    const int id = cup->id();
    cups_.emplace(id, std::move(cup));
}
