#pragma once
#include "cup.hpp"

// A cup that players enter on their own; participant keys are usernames.
class IndividualCup : public Cup {
public:
    using Cup::Cup;

    void enroll(Database& database, const std::string& player,
                const std::optional<std::string>& teamArgument) override;
};
