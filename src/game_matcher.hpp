#pragma once

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <string>
#include <string_view>

namespace streamsense {

constexpr uint64_t fnv1a_64(std::string_view text) noexcept {
    uint64_t hash = 14695981039346656037ULL;
    for (unsigned char ch : text) {
        hash ^= ch;
        hash *= 1099511628211ULL;
    }
    return hash;
}

inline std::string normalize_game_name(std::string_view raw) {
    std::string lower;
    lower.reserve(raw.size());

    for (unsigned char ch : raw) {
        lower.push_back(static_cast<char>(std::tolower(ch)));
    }

    // Strip a trailing ".exe" suffix if present
    constexpr std::string_view exe_suffix = ".exe";
    if (lower.size() >= exe_suffix.size() &&
        lower.compare(lower.size() - exe_suffix.size(), exe_suffix.size(), exe_suffix) == 0) {
        lower.erase(lower.size() - exe_suffix.size());
    }

    // Keep letters, digits, and spaces; turn punctuation/symbols into spaces
    std::string cleaned;
    cleaned.reserve(lower.size());
    for (unsigned char ch : lower) {
        if (std::isalnum(ch) || ch == ' ') {
            cleaned.push_back(static_cast<char>(ch));
        } else {
            cleaned.push_back(' ');
        }
    }

    // Collapse repeated spaces and trim leading/trailing spaces
    std::string result;
    result.reserve(cleaned.size());
    bool prev_space = true;
    for (char ch : cleaned) {
        if (ch == ' ') {
            if (!prev_space) {
                result.push_back(' ');
                prev_space = true;
            }
        } else {
            result.push_back(ch);
            prev_space = false;
        }
    }

    if (!result.empty() && result.back() == ' ') {
        result.pop_back();
    }

    return result;
}

inline uint64_t game_match_hash(std::string_view raw) {
    return fnv1a_64(normalize_game_name(raw));
}

} // namespace streamsense