#pragma once
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>

inline std::string get_gd_key_name(const std::string& key) {
    static const std::unordered_map<std::string, std::string> keys = {
        {"1", "LevelID / UserName"},
        {"2", "LevelName / UserID"},
        {"3", "Description (Base64)"},
        {"4", "LevelString"},
        {"5", "Version"},
        {"6", "PlayerID"},
        {"8", "DifficultyDenominator"},
        {"9", "DifficultyNumerator"},
        {"10", "Downloads"},
        {"12", "OfficialSong"},
        {"13", "GameVersion"},
        {"14", "Likes"},
        {"15", "Length"},
        {"16", "AccountID"},
        {"17", "Demon"},
        {"18", "Stars"},
        {"19", "FeatureScore"},
        {"25", "Auto"},
        {"27", "Password (XOR)"},
        {"28", "UploadDate"},
        {"29", "UpdateDate"},
        {"30", "CopiedID"},
        {"35", "CustomSongID"},
        {"42", "Epic"},
        {"45", "Objects"},
        {"46", "EditorTime"},
        {"57", "VerificationTime"}
    };
    auto it = keys.find(key);
    return (it != keys.end()) ? it->second : "Key_" + key;
}

inline std::vector<std::string> split(const std::string& s, char delimiter) {
    std::vector<std::string> tokens;
    std::string token;
    std::istringstream tokenStream(s);
    while (std::getline(tokenStream, token, delimiter)) {
        tokens.push_back(token);
    }
    return tokens;
}

inline std::vector<std::string> parse_gd_response_lines(const std::string& raw) {
    std::vector<std::string> lines;
    if (raw.empty()) {
        lines.push_back("[Empty Response]");
        return lines;
    }
    if (raw[0] == '-' || raw == "1") {
        lines.push_back("[Status Code Returned]: " + raw);
        return lines;
    }

    auto sections = split(raw, '#');
    for (size_t s = 0; s < sections.size(); ++s) {
        lines.push_back("=== Section " + std::to_string(s) + " ===");
        auto objects = split(sections[s], '|');
        for (size_t o = 0; o < objects.size(); ++o) {
            lines.push_back("  [Object " + std::to_string(o) + "]");
            auto pairs = split(objects[o], ':');
            for (size_t i = 0; i + 1 < pairs.size(); i += 2) {
                lines.push_back("    " + pairs[i] + " (" + get_gd_key_name(pairs[i]) + ") = " + pairs[i + 1]);
            }
        }
    }
    return lines;
}
