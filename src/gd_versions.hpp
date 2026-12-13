#pragma once
#include <string>
#include <vector>

struct GDVersionProfile {
    std::string label;
    int gameVersion;
    int binaryVersion;
    int vkey; // 0 if unused in that version
    bool is_2_1;
};

inline const std::vector<GDVersionProfile>& get_gd_versions() {
    static const std::vector<GDVersionProfile> versions = {
        {"2.2091 (Latest)", 22, 50, 50, false},
        {"2.209",           22, 49, 49, false},
        {"2.2081",          22, 47,  0, false},
        {"2.208",           22, 46,  0, false},
        {"2.2074",          22, 45,  0, false},
        {"2.206",           22, 42,  0, false},
        {"2.200",           22, 37,  0, false},
        {"2.113",           21, 35,  0, true}
    };
    return versions;
}

inline std::string build_common_params(const GDVersionProfile& v, const std::string& secret = "Wmfd2893gb7") {
    std::string params = "gameVersion=" + std::to_string(v.gameVersion) +
        "&binaryVersion=" + std::to_string(v.binaryVersion) +
        "&gdw=0&secret=" + secret;
    if (v.vkey > 0) {
        params += "&vkey=" + std::to_string(v.vkey);
    }
    return params;
}

