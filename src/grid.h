#ifndef CUBE_ARCHITECT_GRID_H
#define CUBE_ARCHITECT_GRID_H

#include "raylib.h"

enum { SIDE = 16, CELL_COUNT = SIDE * SIDE * SIDE, NO_CELL = -1 };

typedef struct {
    bool occupied;
    Color color;
} Cube;

typedef struct {
    Cube cells[CELL_COUNT];
} Grid;

Vector3 cell_corner(int index);
int adjacent_cell(const Grid *grid, int index, Vector3 normal);
int pick_placement(const Grid *grid, Ray ray);
Mesh build_grid_mesh(const Grid *grid);

#endif
