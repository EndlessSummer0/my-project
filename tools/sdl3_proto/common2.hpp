// Text + white-flash comparison, shared bits.
#pragma once
#include "common.hpp"
#include "../../font_data.hpp"
inline std::string line(int k, int f, bool dynamic) {
    char b[64]; std::snprintf(b, sizeof b, dynamic ? "Gold %d  HP %d/%d  Turn %d" : "Skill %d: Power Strike", k, 100 + (f + k) % 50, 150, f / 10);
    return b;
}
