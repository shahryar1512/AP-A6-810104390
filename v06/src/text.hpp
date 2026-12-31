#pragma once
#include <optional>
#include <string>
#include <vector>

std::vector<std::string> split(const std::string& text, char separator);
std::vector<std::string> splitWords(const std::string& text);
std::string join(const std::vector<std::string>& items, const std::string& separator);
std::optional<int> parsePositiveInt(const std::string& text);
