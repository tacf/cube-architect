#include "grid.h"

#include <math.h>

Vector3 cell_corner(int index) {
    return (Vector3){index % SIDE, index / SIDE % SIDE, index / (SIDE * SIDE)};
}

int adjacent_cell(const Grid *grid, int index, Vector3 normal) {
    if (index < 0 || index >= CELL_COUNT)
        return NO_CELL;

    // Break ties at edges and corners in X, Y, Z order.
    float x = fabsf(normal.x), y = fabsf(normal.y), z = fabsf(normal.z);
    int axis = (x >= y && x >= z) ? 0 : (y >= z ? 1 : 2);
    float component[] = {normal.x, normal.y, normal.z};
    if (component[axis] == 0)
        return NO_CELL;

    const int strides[] = {1, SIDE, SIDE * SIDE};
    int step = component[axis] > 0 ? 1 : -1;
    int coordinate = index / strides[axis] % SIDE;
    if (coordinate + step < 0 || coordinate + step >= SIDE)
        return NO_CELL;

    int neighbor = index + step * strides[axis];
    return grid->cells[neighbor].occupied ? NO_CELL : neighbor;
}

int pick_placement(const Grid *grid, Ray ray) {
    int nearest = NO_CELL;
    float distance = INFINITY;
    Vector3 normal = {0};
    for (int i = 0; i < CELL_COUNT; ++i) {
        if (!grid->cells[i].occupied)
            continue;
        Vector3 p = cell_corner(i);
        BoundingBox box = {p, {p.x + 1, p.y + 1, p.z + 1}};
        RayCollision hit = GetRayCollisionBox(ray, box);
        if (hit.hit && fmaxf(hit.distance, 0) < distance) {
            nearest = i;
            distance = fmaxf(hit.distance, 0);
            normal = hit.normal;
        }
    }
    return adjacent_cell(grid, nearest, normal);
}
