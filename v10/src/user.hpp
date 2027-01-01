#pragma once
#include <map>
#include <string>

enum class Role { Admin, Player };

struct Skills {
    int speed = 0;
    int strength = 0;
    int accuracy = 0;
    int stamina = 0;
    int experience = 0;
};

class User {
public:
    User(std::string name, std::string password, Role role, Skills skills);

    const std::string& name() const { return name_; }
    Role role() const { return role_; }
    bool hasPassword(const std::string& password) const { return password_ == password; }
    // Weighted sum of the skills.
    int power(const Skills& weights) const;

private:
    std::string name_;
    std::string password_;
    Role role_;
    Skills skills_;
};

using UserMap = std::map<std::string, User>;

UserMap loadUsers(const std::string& path);
