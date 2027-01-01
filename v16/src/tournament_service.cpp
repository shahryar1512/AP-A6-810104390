#include "tournament_service.hpp"

#include <memory>
#include <utility>

#include "errors.hpp"
#include "golpooch_cup.hpp"
#include "rps_cup.hpp"
#include "sport_cups.hpp"

namespace {
const std::string DISABLED = "0";
const std::string KNOCKOUT = "1";
const std::string LEAGUE = "2";

void validate(const GameChoices& choices) {
    bool anyEnabled = false;
    for (const std::string& choice : {choices.football, choices.rps, choices.basketball,
                                      choices.volleyball, choices.golpooch}) {
        if (choice != DISABLED && choice != KNOCKOUT && choice != LEAGUE) throw BadRequest();
        anyEnabled = anyEnabled || choice != DISABLED;
    }
    if (!anyEnabled) throw BadRequest();
}
}  // namespace

void TournamentService::create(const std::string& name, const GameChoices& choices) {
    validate(choices);
    for (const auto& [id, tournament] : database_.tournaments())
        if (tournament.name() == name) throw BadRequest();

    Tournament tournament(database_.ids().next(), name);
    // Cup ids are assigned in this order.
    addCup<FootballCup>(tournament, choices.football);
    addCup<RpsCup>(tournament, choices.rps);
    addCup<BasketballCup>(tournament, choices.basketball);
    addCup<VolleyballCup>(tournament, choices.volleyball);
    addCup<GolpoochCup>(tournament, choices.golpooch);
    database_.add(std::move(tournament));
}

template <typename CupType>
void TournamentService::addCup(Tournament& tournament, const std::string& choice) {
    if (choice == DISABLED) return;
    auto cup = std::make_unique<CupType>(database_.ids().next(), tournament.id(), choice == LEAGUE);
    tournament.addCup(cup->id());
    database_.add(std::move(cup));
}

void TournamentService::start(int tournamentId) {
    Tournament& tournament = database_.tournament(tournamentId);
    if (!tournament.isInRegistration()) throw BadRequest();
    tournament.setState(TournamentState::Running);
    for (auto& [id, invitation] : database_.invitations())
        if (invitation.tournamentId() == tournamentId && invitation.isPending())
            invitation.reject();
    for (const int cupId : tournament.cupIds())
        database_.cup(cupId).start(database_, database_.ids());
    finishIfComplete(tournament);
}

void TournamentService::startMatch(int matchId) {
    const auto [cup, match] = database_.match(matchId);
    Tournament& tournament = database_.tournament(cup.tournamentId());
    if (tournament.state() != TournamentState::Running || match.isFinished()) throw BadRequest();
    cup.play(match, database_, database_.ids());
    finishIfComplete(tournament);
}

void TournamentService::setStrategy(const std::string& player, int tournamentId,
                                    const std::string& name, const std::string& moves) {
    Tournament& tournament = database_.tournament(tournamentId);
    const Cup* cup = findRpsCup(tournament);
    if (!cup || cup->isOver()) throw BadRequest();
    if (!cup->hasParticipant(player)) throw NotFound();
    if (!cup->isLeague() && cup->hasLost(player)) throw BadRequest();
    tournament.setStrategy(player, makeStrategy(name, moves));
}

void TournamentService::setGolpoochStrategy(const std::string& player, int matchId,
                                            const std::string& hide, const std::string& guess) {
    const auto [cup, match] = database_.match(matchId);
    auto* game = dynamic_cast<GolpoochCup*>(&cup);
    if (!game) throw BadRequest();
    game->setMoves(player, matchId, hide, guess);
}

void TournamentService::setLineup(const std::string& captain, int matchId, const Lineup& lineup) {
    const auto [cup, match] = database_.match(matchId);
    cup.setLineup(database_, match, captain, lineup);
}

void TournamentService::finishIfComplete(Tournament& tournament) {
    for (const int cupId : tournament.cupIds())
        if (!database_.cup(cupId).isOver()) return;
    tournament.setState(TournamentState::Finished);
}

Cup* TournamentService::findRpsCup(const Tournament& tournament) {
    for (const int cupId : tournament.cupIds()) {
        Cup& cup = database_.cup(cupId);
        if (dynamic_cast<RpsCup*>(&cup)) return &cup;
    }
    return nullptr;
}
