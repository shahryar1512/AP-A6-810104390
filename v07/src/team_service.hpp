#pragma once
#include <optional>
#include <string>

#include "database.hpp"

// Teams, invitations and cup registration.
class TeamService {
public:
    explicit TeamService(Database& database) : database_(database) {}

    void createTeam(const std::string& captain, int tournamentId, const std::string& name,
                    std::size_t size);
    void invite(const std::string& captain, int teamId, const std::string& invitee);
    void accept(const std::string& player, int invitationId);
    void reject(const std::string& player, int invitationId);
    void enroll(const std::string& player, int cupId,
                const std::optional<std::string>& teamArgument);

private:
    bool hasCupForTeamSize(const Tournament& tournament, std::size_t size);
    void rejectPendingInvitations(int teamId);
    bool hasPendingInvitation(int teamId, const std::string& user);
    Invitation& pendingInvitationFor(const std::string& player, int invitationId);

    Database& database_;
};
