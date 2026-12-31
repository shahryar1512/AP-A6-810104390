#pragma once
#include <memory>
#include <string>

// A player's rock-paper-scissors behaviour. Moves are 'R', 'P' or 'S'.
class Strategy {
public:
    static constexpr int ROUNDS = 5;

    virtual ~Strategy() = default;
    virtual char move(int round, char opponentPrevious) const = 0;
};

class SequenceStrategy : public Strategy {
public:
    explicit SequenceStrategy(std::string moves);
    char move(int round, char opponentPrevious) const override;

private:
    std::string moves_;
};

class CounterStrategy : public Strategy {
public:
    char move(int round, char opponentPrevious) const override;
};

// Throws BadRequest for an unknown name or an invalid CUSTOM sequence.
std::unique_ptr<Strategy> makeStrategy(const std::string& name, const std::string& moves);
const Strategy& defaultStrategy();
bool beats(char move, char other);
