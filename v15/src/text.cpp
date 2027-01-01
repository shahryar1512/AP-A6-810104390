#include "text.hpp"

#include <charconv>
#include <sstream>

std::vector<std::string> split(const std::string& text, char separator) {
    std::istringstream input(text);
    std::vector<std::string> parts;
    std::string part;
    while (std::getline(input, part, separator)) parts.push_back(part);
    return parts;
}

std::vector<std::string> splitWords(const std::string& text) {
    std::istringstream input(text);
    std::vector<std::string> words;
    std::string word;
    while (input >> word) words.push_back(word);
    return words;
}

std::string join(const std::vector<std::string>& items, const std::string& separator) {
    std::string result;
    for (const auto& item : items) {
        if (!result.empty()) result += separator;
        result += item;
    }
    return result;
}

std::optional<int> parsePositiveInt(const std::string& text) {
    int value = 0;
    const char* end = text.data() + text.size();
    const auto [last, error] = std::from_chars(text.data(), end, value);
    if (error != std::errc() || last != end || value <= 0) return std::nullopt;
    return value;
}
