#include "user.hpp"

#include <fstream>
#include <stdexcept>
#include <utility>

#include "text.hpp"

namespace {

enum Column { NAME, PASSWORD, ROLE, SPEED, STRENGTH, ACCURACY, STAMINA, EXPERIENCE, COLUMN_COUNT };

User parseUser(const std::vector<std::string>& fields) {
    const Role role = fields[ROLE] == "admin" ? Role::Admin : Role::Player;
    const Skills skills{std::stoi(fields[SPEED]), std::stoi(fields[STRENGTH]),
                        std::stoi(fields[ACCURACY]), std::stoi(fields[STAMINA]),
                        std::stoi(fields[EXPERIENCE])};
    return User(fields[NAME], fields[PASSWORD], role, skills);
}
}  // namespace

User::User(std::string name, std::string password, Role role, Skills skills)
    : name_(std::move(name)), password_(std::move(password)), role_(role), skills_(skills) {}

int User::power(const Skills& weights) const {
    return skills_.speed * weights.speed + skills_.strength * weights.strength +
           skills_.accuracy * weights.accuracy + skills_.stamina * weights.stamina +
           skills_.experience * weights.experience;
}

UserMap loadUsers(const std::string& path) {
    std::ifstream file(path);
    if (!file) throw std::runtime_error("Cannot open users file: " + path);
    UserMap users;
    std::string line;
    std::getline(file, line);  // header
    while (std::getline(file, line)) {
        const auto fields = split(line, ',');
        if (fields.size() != COLUMN_COUNT) continue;
        User user = parseUser(fields);
        users.insert_or_assign(user.name(), std::move(user));
    }
    return users;
}
