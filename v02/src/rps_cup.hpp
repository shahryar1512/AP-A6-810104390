#pragma once
#include "cup.hpp"

class RpsCup : public Cup {
public:
    using Cup::Cup;

    bool includesPlayer(const Database& database, const std::string& player) const override;
    std::string game() const override { return "rps"; }
    void enroll(Database& database, const std::string& player,
                const std::optional<std::string>& teamArgument) override;

private:
    Score scoreMatch(const Match& match, const Database& database,
                     const Tournament& tournament) const override;
};
