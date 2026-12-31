#pragma once
#include <string>
#include <utility>

enum class InvitationStatus { Pending, Accepted, Rejected };

class Invitation {
public:
    Invitation(int id, int teamId, int tournamentId, std::string user)
        : id_(id), teamId_(teamId), tournamentId_(tournamentId), user_(std::move(user)) {}

    int id() const { return id_; }
    int teamId() const { return teamId_; }
    int tournamentId() const { return tournamentId_; }
    const std::string& user() const { return user_; }
    bool isPending() const { return status_ == InvitationStatus::Pending; }

    void accept() { status_ = InvitationStatus::Accepted; }
    void reject() { status_ = InvitationStatus::Rejected; }

private:
    int id_;
    int teamId_;
    int tournamentId_;
    std::string user_;
    InvitationStatus status_ = InvitationStatus::Pending;
};
