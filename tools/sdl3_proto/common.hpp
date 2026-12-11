// Shared by the SFML and SDL3 comparison programs: same pictures, same workload.
#pragma once
#include <algorithm>
#include <chrono>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <string>
#include <vector>
#include "../../art_data.hpp"
inline long rssKiB() {
    std::ifstream f("/proc/self/status"); std::string l;
    while (std::getline(f, l)) if (l.rfind("VmRSS:", 0) == 0) return std::stol(l.substr(6));
    return -1;
}
// The first 66 hero/monster idle pictures: about the size of the real menu set.
inline std::vector<const ArtBlob*> pickBlobs() {
    std::vector<const ArtBlob*> v;
    for (int i = 0; i < ART_BLOB_COUNT && v.size() < 66; ++i) {
        const std::string n = ART_BLOBS[i].name;
        if ((n.rfind("hero_", 0) == 0 || n.rfind("mon_", 0) == 0) && n.find("_idle") != std::string::npos) v.push_back(&ART_BLOBS[i]);
    }
    return v;
}
inline double nowMs() { return std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now().time_since_epoch()).count(); }
inline void report(const char* lib, double startup, long rssLoaded, std::vector<double>& t, long rssEnd, int textures) {
    std::sort(t.begin(), t.end());
    auto q = [&](double p) { return t[(size_t)(p * (t.size() - 1))]; };
    std::printf("%s,startup_ms,%.0f,textures,%d,rss_loaded_kib,%ld,rss_end_kib,%ld,p50_ms,%.2f,p95_ms,%.2f,p99_ms,%.2f\n",
                lib, startup, textures, rssLoaded, rssEnd, q(0.5), q(0.95), q(0.99));
}
