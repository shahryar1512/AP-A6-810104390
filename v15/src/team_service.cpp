#include "team_service.hpp"

#include "errors.hpp"

void TeamService::createTeam(const std::string& captain, int tournamentId,
                             const std::string& name, std::size_t size) {
    const Tournament& tournament = database_.tournament(tournamentId);
    if (!tournament.isInRegistration() || !hasCupForTeamSize(tournament, size)) throw BadRequest();
    for (const auto& [id, team] : database_.teams())
        if (team.tournamentId() == tournamentId && team.name() == name) throw BadRequest();
    database_.add(Team(database_.ids().next(), tournamentId, name, captain, size));
}

void TeamService::invite(const std::string& captain, int teamId, const std::string& invitee) {
    const Team& team = database_.team(teamId);
    if (team.captain() != captain) throw PermissionDenied();
    const User& user = database_.user(invitee);
    const Tournament& tournament = database_.tournament(team.tournamentId());
    if (team.isFull() || invitee == team.captain() || user.role() != Role::Player ||
        !tournament.isInRegistration() ||
        team.hasMember(invitee) || hasPendingInvitation(teamId, invitee))
        throw BadRequest();
    database_.add(Invitation(database_.ids().next(), teamId, team.tournamentId(), invitee));
}

void TeamService::accept(const std::string& player, int invitationId) {
    Invitation& invitation = pendingInvitationFor(player, invitationId);
    Team& team = database_.team(invitation.teamId());
    if (team.isFull() || team.hasMember(player)) throw BadRequest();
    team.addMember(player);
    invitation.accept();
    if (team.isFull()) rejectPendingInvitations(team.id());
}

void TeamService::reject(const std::string& player, int invitationId) {
    pendingInvitationFor(player, invitationId).reject();
}

void TeamService::enroll(const std::string& player, int cupId,
                         const std::optional<std::string>& teamArgument) {
    Cup& cup = database_.cup(cupId);
    if (!database_.tournament(cup.tournamentId()).isInRegistration()) throw BadRequest();
    cup.enroll(database_, player, teamArgument);
}

bool TeamService::hasCupForTeamSize(const Tournament& tournament, std::size_t size) {
    for (const int cupId : tournament.cupIds())
        if (database_.cup(cupId).teamSize() == size) return true;
    return false;
}

void TeamService::rejectPendingInvitations(int teamId) {
    for (auto& [id, invitation] : database_.invitations())
        if (invitation.teamId() == teamId && invitation.isPending()) invitation.reject();
}

bool TeamService::hasPendingInvitation(int teamId, const std::string& user) {
    for (const auto& [id, invitation] : database_.invitations())
        if (invitation.teamId() == teamId && invitation.user() == user && invitation.isPending())
            return true;
    return false;
}

Invitation& TeamService::pendingInvitationFor(const std::string& player, int invitationId) {
    Invitation& invitation = database_.invitation(invitationId);
    if (invitation.user() != player) throw PermissionDenied();
    if (!invitation.isPending()) throw BadRequest();
    return invitation;
}
