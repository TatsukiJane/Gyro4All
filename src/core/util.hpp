// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2026 gfgerard and the Gyro4All contributors
// Additional permissions under GNU GPL version 3 section 7: see COPYING.md

#pragma once
// Small helpers shared by the core and the engine modules.
#include <cmath>
#include <string.h>
#include <string>
#include <vector>

namespace gyro4all {

// Items of a separated list, trimmed of spaces and tabs (a hand-edited "Views=Clamp <tab>" must still name
// [View.Clamp]); empty items are dropped.
inline std::vector<std::string> split(const std::string& text, char sep) {
    std::vector<std::string> out;
    size_t start = 0;
    while (start <= text.size()) {
        size_t end = text.find(sep, start);
        if (end == std::string::npos) end = text.size();
        std::string item = text.substr(start, end - start);
        auto blank = [](char c) { return c == ' ' || c == '\t'; };
        while (!item.empty() && blank(item.front())) item.erase(item.begin());
        while (!item.empty() && blank(item.back())) item.pop_back();
        if (!item.empty()) out.push_back(item);
        start = end + 1;
    }
    return out;
}

// Whether the list names this item, ignoring case (ASCII), e.g. a weapon in GyroOffWeapons=.
inline bool list_has(const std::vector<std::string>& list, const std::string& item) {
    for (const std::string& entry : list)
        if (entry.size() == item.size() && _strnicmp(entry.c_str(), item.c_str(), item.size()) == 0) return true;
    return false;
}

// An angle in degrees, wrapped to [-180, 180].
inline double wrap180(double a) {
    a = std::fmod(a, 360.0);
    if (a > 180) a -= 360;
    if (a < -180) a += 360;
    return a;
}

}  // namespace gyro4all
