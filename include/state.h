#pragma once

#include <raylib.h>



struct Cell {
    int id;    
    Color col; 
};

inline bool isEmpty(const Cell &c) {
    return c.id == 0;
}


inline bool colorEquals(const Color &a, const Color &b) {
    return a.r == b.r && a.g == b.g && a.b == b.b && a.a == b.a;
}



constexpr int PALETTE_COUNT = 7;
extern const Cell PALETTE[PALETTE_COUNT];


Cell paletteAt(int idx);

