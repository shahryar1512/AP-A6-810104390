#include "cup.hpp"

#include <algorithm>

#include "database.hpp"
#include "errors.hpp"

namespace {
constexpr int WIN_POINTS = 3;
constexpr int DRAW_POINTS = 1;

void recordResult(Standing& standing, const Match& match, int scored, int conceded) {
    standing.diff += scored - conceded;
    if (match.isDraw())
        ++standing.draws;
    else if (match.winner() == standing.participant)
        ++standing.wins;
    else
        ++standing.losses;
}
}  // namespace

std::string toString(CupState state) {
    switch (state) {
        case CupState::Pending: return "PENDING";
        case CupState::Running: return "RUNNING";
        case CupState::Finished: return "FINISHED";
        default: return "SKIPPED";
    }
}

int Standing::points() const { return wins * WIN_POINTS + draws * DRAW_POINTS; }

Match* Cup::findMatch(int matchId) {
    for (auto& match : matches_)
        if (match.id() == matchId) return &match;
    return nullptr;
}

bool Cup::hasParticipant(const std::string& key) const {
    return std::find(participants_.begin(), participants_.end(), key) != participants_.end();
}

bool Cup::hasLost(const std::string& key) const {
    return std::any_of(matches_.begin(), matches_.end(), [&key](const Match& match) {
        return match.isFinished() && match.involves(key) && match.winner() != key;
    });
}

bool Cup::includesPlayer(const Database& database, const std::string& player) const {
    return std::any_of(participants_.begin(), participants_.end(), [&](const std::string& key) {
        return isSideOf(database, key, player);
    });
}

std::vector<Standing> Cup::standings() const {
    std::vector<Standing> table;
    for (const auto& participant : participants_) table.push_back({participant});

    for (const Match& match : matches_) {
        if (!match.isFinished()) continue;
        const Score score = match.score();
        recordResult(table[entryNumber(match.left()) - 1], match, score.left, score.right);
        recordResult(table[entryNumber(match.right()) - 1], match, score.right, score.left);
    }

    // The table starts in entry order, which a stable sort keeps as the last tie-breaker.
    std::stable_sort(table.begin(), table.end(), [](const Standing& first, const Standing& second) {
        if (first.points() != second.points()) return first.points() > second.points();
        if (first.diff != second.diff) return first.diff > second.diff;
        return first.wins > second.wins;
    });
    return table;
}

std::size_t Cup::entryNumber(const std::string& key) const {
    const auto found = std::find(participants_.begin(), participants_.end(), key);
    return static_cast<std::size_t>(found - participants_.begin()) + 1;
}

void Cup::start(Database& database, IdGenerator& ids) {
    if (participants_.size() < MIN_PARTICIPANTS) {
        state_ = CupState::Skipped;
        return;
    }
    state_ = CupState::Running;
    if (league_)
        createLeagueMatches(ids);
    else
        createKnockoutMatches(database, ids);
}

void Cup::createLeagueMatches(IdGenerator& ids) {
    int position = 1;
    for (std::size_t i = 0; i < participants_.size(); ++i)
        for (std::size_t j = i + 1; j < participants_.size(); ++j)
            addMatch(ids, 1, position++, participants_[i], participants_[j]);
}

void Cup::createKnockoutMatches(Database& database, IdGenerator& ids) {
    std::size_t bracketSize = 1;
    while (bracketSize * 2 <= participants_.size()) bracketSize *= 2;

    // The latest entrants are dropped until a full bracket remains.
    while (participants_.size() > bracketSize) {
        onDropped(database, participants_.back());
        participants_.pop_back();
    }

    for (std::size_t i = 0; i < bracketSize; i += 2)
        addMatch(ids, 1, static_cast<int>(i / 2 + 1), participants_[i], participants_[i + 1]);
}

void Cup::play(Match& match, Database& database, IdGenerator& ids) {
    if (state_ != CupState::Running || match.isFinished()) throw BadRequest();

    decide(match, database);
    if (league_) {
        finishLeagueIfComplete();
    } else {
        const Match finished = match;  // advancing may reallocate the matches
        advance(finished, ids);
    }
}

void Cup::decide(Match& match, Database& database) const {
    const Score score = scoreMatch(match, database, database.tournament(tournamentId_));
    if (score.left != score.right) {
        const std::string& winner = score.left > score.right ? match.left() : match.right();
        match.finish(score, winner, decision::SCORE);
    } else if (league_) {
        match.finish(score, decision::NO_WINNER, decision::DRAW);
    } else if (const auto tieBreak = breakTie(match, database)) {
        match.finish(score, tieBreak->winner, tieBreak->reason);
    } else {
        const bool leftIsEarlier = entryNumber(match.left()) < entryNumber(match.right());
        const std::string& winner = leftIsEarlier ? match.left() : match.right();
        match.finish(score, winner, decision::ENTRY_NUMBER);
    }
}

void Cup::finishLeagueIfComplete() {
    const bool allFinished = std::all_of(matches_.begin(), matches_.end(),
                                         [](const Match& match) { return match.isFinished(); });
    if (!allFinished) return;
    state_ = CupState::Finished;
    champion_ = standings().front().participant;
}

void Cup::advance(const Match& finished, IdGenerator& ids) {
    const std::size_t matchesInLevel = participants_.size() >> finished.level();
    if (matchesInLevel == 1) {
        state_ = CupState::Finished;
        champion_ = finished.winner();
        return;
    }
    const bool isLeft = finished.position() % 2 == 1;
    const int sibling = finished.position() + (isLeft ? 1 : -1);
    for (const auto& other : matches_) {
        if (other.level() != finished.level() || other.position() != sibling || !other.isFinished())
            continue;
        const std::string left = isLeft ? finished.winner() : other.winner();
        const std::string right = isLeft ? other.winner() : finished.winner();
        addMatch(ids, finished.level() + 1, (finished.position() + 1) / 2, left, right);
        return;
    }
}

void Cup::addMatch(IdGenerator& ids, int level, int position, const std::string& left,
                   const std::string& right) {
    matches_.emplace_back(ids.next(), level, position, left, right);
}

void Cup::setLineup(Database&, Match&, const std::string&, const Lineup&) { throw BadRequest(); }

std::optional<Cup::TieBreak> Cup::breakTie(const Match&, const Database&) const {
    return std::nullopt;
}

void Cup::onDropped(Database&, const std::string&) {}
