#pragma once
#include <functional>
#include <map>
#include <string>
#include <utility>

#include "database.hpp"
#include "report_service.hpp"
#include "request.hpp"
#include "team_service.hpp"
#include "tournament_service.hpp"

// Maps input lines to services and applies the error priority of the specification:
// verb, command, format, permission, then command-specific errors.
class CommandProcessor {
public:
    explicit CommandProcessor(UserMap users);

    std::string process(const std::string& line);

private:
    enum class Access { Guest, LoggedIn, Admin, Player };
    // Parsing a request checks its format and yields the action to run once permitted.
    using Action = std::function<std::string()>;
    using Parser = std::function<Action(const Request&)>;

    struct Command {
        Access access;
        Parser parse;
    };

    void registerSessionCommands();
    void registerAdminCommands();
    void registerPlayerCommands();
    void registerReportCommands();
    Action parseRpsStrategy(const Request& request);
    Action parseGolpoochStrategy(const Request& request);
    void add(const std::string& verb, const std::string& name, Access access, Parser parse);

    std::string execute(const Request& request);
    void authorize(Access access) const;
    const User& currentUser() const { return database_.user(currentUser_); }

    Database database_;
    TournamentService tournaments_;
    TeamService teams_;
    ReportService reports_;
    std::string currentUser_;
    std::map<std::pair<std::string, std::string>, Command> commands_;
};
