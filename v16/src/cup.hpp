#pragma once
#include <cstddef>
#include <optional>
#include <string>
#include <vector>

#include "id_generator.hpp"
#include "match.hpp"

class Database;
class Tournament;

enum class CupState { Pending, Running, Finished, Skipped };

std::string toString(CupState state);

// One row of a league table.
struct Standing {
    std::string participant;
    int wins = 0;
    int draws = 0;
    int losses = 0;
    int diff = 0;

    int played() const { return wins + draws + losses; }
    int points() const;
};

// A competition cup. Game-specific rules live in the derived classes.
class Cup {
public:
    static constexpr std::size_t MIN_PARTICIPANTS = 2;

    Cup(int id, int tournamentId, bool league)
        : id_(id), tournamentId_(tournamentId), league_(league) {}
    virtual ~Cup() = default;

    int id() const { return id_; }
    int tournamentId() const { return tournamentId_; }
    CupState state() const { return state_; }
    bool isLeague() const { return league_; }
    bool isOver() const { return state_ == CupState::Finished || state_ == CupState::Skipped; }
    const std::string& champion() const { return champion_; }
    // In registration order, so the entry number is index + 1.
    const std::vector<std::string>& participants() const { return participants_; }
    const std::vector<Match>& matches() const { return matches_; }
    Match* findMatch(int matchId);
    bool hasParticipant(const std::string& key) const;
    bool hasLost(const std::string& key) const;
    bool includesPlayer(const Database& database, const std::string& player) const;
    // Sorted from first to last place.
    std::vector<Standing> standings() const;

    void start(Database& database, IdGenerator& ids);
    void play(Match& match, Database& database, IdGenerator& ids);

    virtual std::string game() const = 0;
    // Number of members a team needs to enter; zero for individual games.
    virtual std::size_t teamSize() const { return 0; }
    virtual void enroll(Database& database, const std::string& player,
                        const std::optional<std::string>& teamArgument) = 0;
    virtual std::string participantName(const Database&, const std::string& key) const {
        return key;
    }
    // True if the player is this participant or belongs to it.
    virtual bool isSideOf(const Database&, const std::string& key,
                          const std::string& player) const {
        return key == player;
    }
    // Team cups override this to validate and store a lineup.
    virtual void setLineup(Database& database, Match& match, const std::string& captain,
                           const Lineup& lineup);

protected:
    struct TieBreak {
        std::string winner;
        std::string reason;
    };

    void addParticipant(const std::string& key) { participants_.push_back(key); }

private:
    virtual Score scoreMatch(const Match& match, const Database& database,
                             const Tournament& tournament) const = 0;
    virtual std::optional<TieBreak> breakTie(const Match& match, const Database& database) const;
    virtual void onDropped(Database& database, const std::string& key);

    std::size_t entryNumber(const std::string& key) const;
    void addMatch(IdGenerator& ids, int level, int position, const std::string& left,
                  const std::string& right);
    void createLeagueMatches(IdGenerator& ids);
    void createKnockoutMatches(Database& database, IdGenerator& ids);
    void decide(Match& match, Database& database) const;
    void advance(const Match& finished, IdGenerator& ids);
    void finishLeagueIfComplete();

    int id_;
    int tournamentId_;
    bool league_;
    CupState state_ = CupState::Pending;
    std::string champion_;
    std::vector<std::string> participants_;
    std::vector<Match> matches_;
};
