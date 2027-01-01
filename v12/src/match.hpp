#pragma once
#include <map>
#include <string>
#include <vector>

// The starters followed by the substitute.
using Lineup = std::vector<std::string>;

// How a finished match was decided, as printed by GET result.
namespace decision {
inline const std::string SCORE = "SCORE";
inline const std::string DRAW = "DRAW";
inline const std::string CAPTAIN = "CAPTAIN";
inline const std::string ENTRY_NUMBER = "ENTRY_NUMBER";
inline const std::string NO_WINNER = "-";
}  // namespace decision

struct Score {
    int left = 0;
    int right = 0;
};

// A participant key is a team id (team games) or a username (individual games).
class Match {
public:
    Match(int id, int level, int position, std::string left, std::string right);

    int id() const { return id_; }
    int level() const { return level_; }
    int position() const { return position_; }
    const std::string& left() const { return left_; }
    const std::string& right() const { return right_; }
    const std::string& winner() const { return winner_; }
    const std::string& decision() const { return decision_; }
    Score score() const { return score_; }
    bool isFinished() const { return finished_; }
    bool isDraw() const { return decision_ == decision::DRAW; }
    bool involves(const std::string& key) const { return left_ == key || right_ == key; }
    const Lineup* lineup(int teamId) const;

    void setLineup(int teamId, Lineup lineup);
    void finish(Score score, const std::string& winner, const std::string& decision);

private:
    int id_;
    int level_;
    int position_;
    std::string left_;
    std::string right_;
    std::string winner_;
    std::string decision_;
    Score score_;
    bool finished_ = false;
    std::map<int, Lineup> lineups_;
};
