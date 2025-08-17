// main.cpp
#include <cstdio>
#include <cmath>
#include "trilateration.h"  // vec3d, GetLocation(...)  (your header)  // :contentReference[oaicite:1]{index=1}

static double dist3(const vec3d& a, const vec3d& b) {
    double dx = a.x - b.x, dy = a.y - b.y, dz = a.z - b.z;
    return std::sqrt(dx*dx + dy*dy + dz*dz);
}

static void printVec(const char* label, const vec3d& v) {
    std::printf("%sX=%.3f  Y=%.3f  Z=%.3f\n", label, v.x, v.y, v.z);
}

int main() {
    // ---- 1) Define 4 anchors (meters). For 2D use, set all z equal (e.g., 0.0) ----
    vec3d anchors[4] = {
        {0.0, 0.0, 2.5},   // A0
        {0.0, 3.66, 2.5},   // A1
        {3.66, 0.0, 2.5},   // A2
        {3.66, 3.66, 2.5}    // A3 (4th anchor)
    };

    // ---- 2) Choose a "true" tag location (meters) to test with ----
    vec3d tagTrue {2.0, 3.0, 0.8};  // change this to try other positions

    // ---- 3) Build synthetic ranges (millimeters) from anchors to tag ----
    int distances_mm[4] = { 769, 3508, 3606, 5173 };

    // ---- 4) Call GetLocation twice: first without 4th anchor selection, then with it ----
    vec3d best;
    int mode;

    // (A) 3-anchor selection: use4thAnchor = 0 (falls back to "lower Z" heuristic)
    mode = GetLocation(&best, 0, anchors, distances_mm);   // :contentReference[oaicite:2]{index=2}
    if (mode >= 0) {
        std::puts("=== Using 3 anchors (use4thAnchor = 0) ===");
        std::printf("Mode returned: %d\n", mode);   // 3 or 4
        printVec("Estimated: ", best);
    } else {
        std::puts("3-anchor solve failed.");
    }

    // (B) 4-anchor selection: use4thAnchor = 1 (uses anchor[3] & ranges_mm[3] to pick between the two candidates)
    mode = GetLocation(&best, 1, anchors, distances_mm);   // :contentReference[oaicite:3]{index=3}
    if (mode >= 0) {
        std::puts("\n=== Using 4th anchor to disambiguate (use4thAnchor = 1) ===");
        std::printf("Mode returned: %d\n", mode);   // 3 or 4
        printVec("Estimated: ", best);
    } else {
        std::puts("4-anchor selection failed.");
    }

    // ---- 5) For reference, print the true tag ----
    // std::puts("\n--- Reference (true tag) ---");
    // printVec("", tagTrue);

    std::puts("\nTip: For true 4-sphere trilateration internally, edit GetLocation to pass (p4, r4) into deca_3dlocate.");
    return 0;
}
