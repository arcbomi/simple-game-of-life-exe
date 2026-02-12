#pragma once

#define M 100
#define N 100

#include <raylib.h>
#include "state.h"



extern Cell mapA[M][N];
extern Cell mapB[M][N];
extern bool useA;
extern bool editMode; 


void randomize();
void clear();
void calculate(const Cell now[M][N], Cell next[M][N]);
void renewMap();
void step();
void toggleCell(int x, int y, const Cell &cell); 
const Cell (*getCurrentMap())[N];





void loadMapFromString(const char *s);

