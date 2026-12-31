#include "request.hpp"

#include "errors.hpp"
#include "text.hpp"

namespace {
enum Position { VERB, COMMAND, QUERY_MARK, FIRST_ARGUMENT };
}  // namespace

Request::Request(std::vector<std::string> words) {
    if (words.size() > VERB) verb_ = words[VERB];
    if (words.size() > COMMAND) command_ = words[COMMAND];
    hasQueryMark_ = words.size() > QUERY_MARK && words[QUERY_MARK] == "?";
    for (std::size_t i = FIRST_ARGUMENT; i < words.size(); i += 2) {
        if (i + 1 < words.size())
            arguments_[words[i]] = words[i + 1];
        else
            danglingKey_ = words[i];
    }
}

std::optional<std::string> Request::find(const std::string& key) const {
    if (danglingKey_ == key) throw BadRequest();
    const auto found = arguments_.find(key);
    if (found == arguments_.end()) return std::nullopt;
    return found->second;
}

const std::string& Request::text(const std::string& key) const {
    const auto found = arguments_.find(key);
    if (found == arguments_.end()) throw BadRequest();
    return found->second;
}

int Request::id(const std::string& key) const {
    const auto value = parsePositiveInt(text(key));
    if (!value) throw BadRequest();
    return *value;
}
