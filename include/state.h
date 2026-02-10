#pragma once

#include <raylib.h>

// Lightweight wrapper for a cell/state: pairs a numeric id with a Color.
// id == 0 is reserved for empty.
struct Cell {
    int id;    // 0 = empty, 1..N = palette entries
    Color col; // visual color for this state
};

inline bool isEmpty(const Cell &c) {
    return c.id == 0;
}

// Compare colors exactly (used to detect empty by color if needed)
inline bool colorEquals(const Color &a, const Color &b) {
    return a.r == b.r && a.g == b.g && a.b == b.b && a.a == b.a;
}

// Central palette exported from state.cpp. id==0 means empty.
// PALETTE_COUNT is constexpr so it can be used in array sizes.
constexpr int PALETTE_COUNT = 7;
extern const Cell PALETTE[PALETTE_COUNT];

// Return a palette cell by index (safe accessor)
Cell paletteAt(int idx);
