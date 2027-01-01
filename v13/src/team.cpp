#include "team.hpp"

#include <algorithm>
#include <utility>

Team::Team(int id, int tournamentId, std::string name, const std::string& captain,
           std::size_t capacity)
    : id_(id),
      capacity_(capacity),
      tournamentId_(tournamentId),
      name_(std::move(name)),
      captain_(captain),
      members_{captain} {}

std::vector<std::string> Team::sortedMembers() const {
    auto sorted = members_;
    std::sort(sorted.begin(), sorted.end());
    return sorted;
}

bool Team::hasMember(const std::string& user) const {
    return std::find(members_.begin(), members_.end(), user) != members_.end();
}
