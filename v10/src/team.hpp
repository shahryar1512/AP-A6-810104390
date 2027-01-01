#pragma once
#include <cstddef>
#include <string>
#include <vector>

class Team {
public:
    Team(int id, int tournamentId, std::string name, const std::string& captain,
         std::size_t capacity);

    int id() const { return id_; }
    int tournamentId() const { return tournamentId_; }
    const std::string& name() const { return name_; }
    const std::string& captain() const { return captain_; }
    const std::vector<std::string>& members() const { return members_; }
    std::vector<std::string> sortedMembers() const;
    bool hasMember(const std::string& user) const;
    bool isFull() const { return members_.size() >= capacity_; }
    std::size_t capacity() const { return capacity_; }
    bool isRegistered() const { return registered_; }

    void addMember(const std::string& user) { members_.push_back(user); }
    void setRegistered(bool registered) { registered_ = registered; }

private:
    int id_;
    std::size_t capacity_;
    int tournamentId_;
    std::string name_;
    std::string captain_;
    std::vector<std::string> members_;
    bool registered_ = false;
};
