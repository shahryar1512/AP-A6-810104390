#pragma once
#include <map>
#include <optional>
#include <string>
#include <vector>

// One input line: VERB command ? key value ...
class Request {
public:
    explicit Request(std::vector<std::string> words);

    const std::string& verb() const { return verb_; }
    const std::string& command() const { return command_; }
    bool hasQueryMark() const { return hasQueryMark_; }
    // Optional argument. Throws BadRequest if the key is given without a value.
    std::optional<std::string> find(const std::string& key) const;
    // Required arguments. Both throw BadRequest if missing or malformed.
    const std::string& text(const std::string& key) const;
    int id(const std::string& key) const;

private:
    std::string verb_;
    std::string command_;
    bool hasQueryMark_ = false;
    std::map<std::string, std::string> arguments_;
    std::string danglingKey_;
};
