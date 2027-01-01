#include "individual_cup.hpp"

#include "errors.hpp"

void IndividualCup::enroll(Database&, const std::string& player,
                           const std::optional<std::string>&) {
    if (hasParticipant(player)) throw BadRequest();
    addParticipant(player);
}
