#include "command_processor.hpp"

#include <utility>

#include "errors.hpp"
#include "text.hpp"

namespace {
const std::string OK = "OK";
const std::string EMPTY = "Empty";

bool isVerb(const std::string& verb) {
    return verb == "GET" || verb == "POST" || verb == "PUT" || verb == "DELETE";
}

std::string listing(const ReportService::Lines& lines) {
    return lines.empty() ? EMPTY : join(lines, "\n");
}

// The team size is validated later by the cup of the match.
Lineup parseLineup(const std::string& starters, const std::string& substitute) {
    if (starters.back() == ',') throw BadRequest();
    Lineup lineup = split(starters, ',');
    for (const std::string& name : lineup)
        if (name.empty()) throw BadRequest();
    lineup.push_back(substitute);
    return lineup;
}
}  // namespace

CommandProcessor::CommandProcessor(UserMap users)
    : database_(std::move(users)),
      tournaments_(database_),
      teams_(database_),
      reports_(database_) {
    registerSessionCommands();
    registerAdminCommands();
    registerPlayerCommands();
    registerReportCommands();
}

std::string CommandProcessor::process(const std::string& line) {
    try {
        return execute(Request(splitWords(line)));
    } catch (const AppError& error) {
        return error.what();
    }
}

std::string CommandProcessor::execute(const Request& request) {
    if (!isVerb(request.verb()) || request.command().empty()) throw BadRequest();
    const auto found = commands_.find({request.verb(), request.command()});
    if (found == commands_.end()) throw NotFound();
    if (!request.hasQueryMark()) throw BadRequest();
    const Action action = found->second.parse(request);
    authorize(found->second.access);
    return action();
}

void CommandProcessor::authorize(Access access) const {
    const bool loggedIn = !currentUser_.empty();
    bool allowed = false;
    switch (access) {
        case Access::Guest: allowed = !loggedIn; break;
        case Access::LoggedIn: allowed = loggedIn; break;
        case Access::Admin: allowed = loggedIn && currentUser().role() == Role::Admin; break;
        case Access::Player: allowed = loggedIn && currentUser().role() == Role::Player; break;
    }
    if (!allowed) throw PermissionDenied();
}

void CommandProcessor::add(const std::string& verb, const std::string& name, Access access,
                           Parser parse) {
    commands_[{verb, name}] = {access, std::move(parse)};
}

void CommandProcessor::registerSessionCommands() {
    add("POST", "login", Access::Guest, [this](const Request& request) -> Action {
        const auto name = request.text("username");
        const auto password = request.text("password");
        return [this, name, password] {
            if (!database_.user(name).hasPassword(password)) throw PermissionDenied();
            currentUser_ = name;
            return OK;
        };
    });
    add("POST", "logout", Access::LoggedIn, [this](const Request&) -> Action {
        return [this] {
            currentUser_.clear();
            return OK;
        };
    });
}

void CommandProcessor::registerAdminCommands() {
    add("POST", "create_tournament", Access::Admin, [this](const Request& request) -> Action {
        const auto name = request.text("name");
        const GameChoices choices{request.text("football"), request.text("rps"),
                                  request.find("basketball").value_or("0"),
                                  request.find("volleyball").value_or("0"),
                                  request.find("golpooch").value_or("0")};
        return [this, name, choices] {
            tournaments_.create(name, choices);
            return OK;
        };
    });
    add("POST", "start_tournament", Access::Admin, [this](const Request& request) -> Action {
        const int id = request.id("tournament");
        return [this, id] {
            tournaments_.start(id);
            return OK;
        };
    });
    add("POST", "start_match", Access::Admin, [this](const Request& request) -> Action {
        const int id = request.id("match");
        return [this, id] {
            tournaments_.startMatch(id);
            return OK;
        };
    });
}

void CommandProcessor::registerPlayerCommands() {
    add("POST", "create_team", Access::Player, [this](const Request& request) -> Action {
        const int tournament = request.id("tournament");
        const auto name = request.text("name");
        const auto size = parsePositiveInt(request.find("size").value_or("3"));
        if (!size) throw BadRequest();
        return [this, tournament, name, size = *size] {
            teams_.createTeam(currentUser_, tournament, name, static_cast<std::size_t>(size));
            return OK;
        };
    });
    add("POST", "invite", Access::Player, [this](const Request& request) -> Action {
        const int team = request.id("team");
        const auto user = request.text("user");
        return [this, team, user] {
            teams_.invite(currentUser_, team, user);
            return OK;
        };
    });
    add("POST", "accept_invitation", Access::Player, [this](const Request& request) -> Action {
        const int id = request.id("invitation");
        return [this, id] {
            teams_.accept(currentUser_, id);
            return OK;
        };
    });
    add("POST", "reject_invitation", Access::Player, [this](const Request& request) -> Action {
        const int id = request.id("invitation");
        return [this, id] {
            teams_.reject(currentUser_, id);
            return OK;
        };
    });
    add("POST", "register", Access::Player, [this](const Request& request) -> Action {
        const int cup = request.id("cup");
        const auto team = request.find("team");
        return [this, cup, team] {
            teams_.enroll(currentUser_, cup, team);
            return OK;
        };
    });
    add("POST", "set_strategy", Access::Player, [this](const Request& request) -> Action {
        const auto game = request.find("game").value_or("rps");
        if (game == "rps") return parseRpsStrategy(request);
        if (game == "golpooch") return parseGolpoochStrategy(request);
        throw BadRequest();
    });
    add("POST", "lineup", Access::Player, [this](const Request& request) -> Action {
        const int match = request.id("match");
        const auto lineup = parseLineup(request.text("starters"), request.text("substitute"));
        return [this, match, lineup] {
            tournaments_.setLineup(currentUser_, match, lineup);
            return OK;
        };
    });
}

CommandProcessor::Action CommandProcessor::parseRpsStrategy(const Request& request) {
    const int tournament = request.id("tournament");
    const auto strategy = request.text("strategy");
    const auto moves = request.find("moves").value_or("");
    return [this, tournament, strategy, moves] {
        tournaments_.setStrategy(currentUser_, tournament, strategy, moves);
        return OK;
    };
}

CommandProcessor::Action CommandProcessor::parseGolpoochStrategy(const Request& request) {
    const int match = request.id("match");
    const auto hide = request.text("hide");
    const auto guess = request.text("guess");
    return [this, match, hide, guess] {
        tournaments_.setGolpoochStrategy(currentUser_, match, hide, guess);
        return OK;
    };
}

void CommandProcessor::registerReportCommands() {
    add("GET", "tournaments", Access::LoggedIn, [this](const Request& request) -> Action {
        const auto mine = request.find("mine");
        if (mine && *mine != "yes") throw BadRequest();
        const bool onlyMine = mine.has_value();
        return [this, onlyMine] { return listing(reports_.tournaments(currentUser(), onlyMine)); };
    });
    add("GET", "cups", Access::LoggedIn, [this](const Request& request) -> Action {
        const int id = request.id("tournament");
        return [this, id] { return listing(reports_.cups(id)); };
    });
    add("GET", "teams", Access::LoggedIn, [this](const Request& request) -> Action {
        const int id = request.id("tournament");
        return [this, id] { return listing(reports_.teams(id)); };
    });
    add("GET", "invitations", Access::Player, [this](const Request& request) -> Action {
        const int id = request.id("tournament");
        return [this, id] { return listing(reports_.invitations(currentUser_, id)); };
    });
    add("GET", "participants", Access::Admin, [this](const Request& request) -> Action {
        const int id = request.id("cup");
        return [this, id] { return listing(reports_.participants(id)); };
    });
    add("GET", "matches", Access::LoggedIn, [this](const Request& request) -> Action {
        const int id = request.id("cup");
        return [this, id] { return listing(reports_.matches(id)); };
    });
    add("GET", "result", Access::LoggedIn, [this](const Request& request) -> Action {
        const int id = request.id("match");
        return [this, id] { return listing(reports_.result(id)); };
    });
    add("GET", "standings", Access::LoggedIn, [this](const Request& request) -> Action {
        const int id = request.id("cup");
        return [this, id] { return listing(reports_.standings(id)); };
    });
    add("GET", "my_matches", Access::Player, [this](const Request& request) -> Action {
        std::optional<int> tournament;
        if (request.find("tournament")) tournament = request.id("tournament");
        const auto status = request.find("status");
        return [this, tournament, status] {
            return listing(reports_.myMatches(currentUser_, tournament, status));
        };
    });
}
