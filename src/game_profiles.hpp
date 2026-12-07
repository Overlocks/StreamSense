#pragma once

#include "game_matcher.hpp"
#include <optional>
#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>

namespace streamsense {

struct GameProfile {
    std::string id;           // Canonical ID, e.g., "geometry-dash"
    std::string display_name; // Shown on overlay, e.g., "Geometry Dash"
    std::string theme_name;   // Theme preset name, e.g., "neon-grid"
    std::vector<std::string> aliases;
};

class GameRegistry {
public:
    void add_profile(const GameProfile& profile) {
        const size_t idx = profiles_.size();
        profiles_.push_back(profile);

        // Index canonical display name, ID, and all aliases using normalized FNV-1a hashes
        register_key(profile.display_name, idx);
        register_key(profile.id, idx);
        for (const auto& alias : profile.aliases) {
            register_key(alias, idx);
        }
    }

    std::optional<GameProfile> resolve(std::string_view input) const {
        const uint64_t key = game_match_hash(input);
        const auto it = hash_to_profile_.find(key);
        if (it == hash_to_profile_.end()) {
            return std::nullopt;
        }
        return profiles_[it->second];
    }

private:
    void register_key(std::string_view raw_key, size_t profile_index) {
        const std::string normalized = normalize_game_name(raw_key);
        if (normalized.empty()) {
            return;
        }
        hash_to_profile_[fnv1a_64(normalized)] = profile_index;
    }

    std::vector<GameProfile> profiles_;
    std::unordered_map<uint64_t, size_t> hash_to_profile_;
};

} // namespace streamsense