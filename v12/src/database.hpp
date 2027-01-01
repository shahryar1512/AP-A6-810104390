#pragma once
#include <map>
#include <memory>

#include "cup.hpp"
#include "id_generator.hpp"
#include "invitation.hpp"
#include "team.hpp"
#include "tournament.hpp"
#include "user.hpp"

struct MatchLocation {
    Cup& cup;
    Match& match;
};

// Owns every entity. Lookups by id throw NotFound.
class Database {
public:
    explicit Database(UserMap users);

    IdGenerator& ids() { return ids_; }
    const User& user(const std::string& name) const;
    bool hasUser(const std::string& name) const { return users_.count(name) > 0; }

    Tournament& tournament(int id);
    Team& team(int id);
    const Team& team(int id) const;
    Invitation& invitation(int id);
    Cup& cup(int id);
    MatchLocation match(int id);

    void add(Tournament tournament);
    void add(Team team);
    void add(Invitation invitation);
    void add(std::unique_ptr<Cup> cup);

    const std::map<int, Tournament>& tournaments() const { return tournaments_; }
    const std::map<int, Team>& teams() const { return teams_; }
    std::map<int, Invitation>& invitations() { return invitations_; }

private:
    UserMap users_;
    IdGenerator ids_;
    std::map<int, Tournament> tournaments_;
    std::map<int, Team> teams_;
    std::map<int, Invitation> invitations_;
    std::map<int, std::unique_ptr<Cup>> cups_;
};
