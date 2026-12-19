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

/* Each face: the neighbour that hides it, its shade, and its 4 corners (winding ccw). */
static const struct {
    int dx, dy, dz;
    float shade;
    Vector3 corners[4];
} faces[6] = {
    {0, 1, 0, 1.00f, {{0, 1, 1}, {1, 1, 1}, {1, 1, 0}, {0, 1, 0}}},  /* top    */
    {0, -1, 0, 0.50f, {{0, 0, 0}, {1, 0, 0}, {1, 0, 1}, {0, 0, 1}}}, /* bottom */
    {0, 0, 1, 0.85f, {{0, 0, 1}, {1, 0, 1}, {1, 1, 1}, {0, 1, 1}}},  /* +z */
    {0, 0, -1, 0.65f, {{0, 1, 0}, {1, 1, 0}, {1, 0, 0}, {0, 0, 0}}}, /* -z */
    {1, 0, 0, 0.75f, {{1, 0, 0}, {1, 1, 0}, {1, 1, 1}, {1, 0, 1}}},  /* +x */
    {-1, 0, 0, 0.60f, {{0, 1, 0}, {0, 0, 0}, {0, 0, 1}, {0, 1, 1}}}, /* -x */
};

static bool occupied(const Grid *grid, int x, int y, int z) {
    if (x < 0 || x >= SIDE || y < 0 || y >= SIDE || z < 0 || z >= SIDE)
        return false;
    return grid->cells[x + y * SIDE + z * SIDE * SIDE].occupied;
}

Mesh build_grid_mesh(const Grid *grid) {
    Mesh mesh = {0};
    int cubes = 0;
    for (int i = 0; i < CELL_COUNT; ++i)
        cubes += grid->cells[i].occupied;
    if (cubes == 0)
        return mesh;

    /* Let's just allocate enough for all faces. Shouldn't be an issue for now */
    mesh.vertices = MemAlloc(cubes * 36 * 3 * sizeof(float));
    mesh.colors = MemAlloc(cubes * 36 * 4);

    static const int quad_to_tris[6] = {0, 1, 2, 0, 2, 3};
    int v = 0;
    for (int i = 0; i < CELL_COUNT; ++i) {
        Cube cube = grid->cells[i];
        if (!cube.occupied)
            continue;
        Vector3 p = cell_corner(i);
        for (int f = 0; f < 6; ++f) {
            if (occupied(grid, p.x + faces[f].dx, p.y + faces[f].dy, p.z + faces[f].dz))
                continue;
            float k = faces[f].shade;
            for (int t = 0; t < 6; ++t, ++v) {
                Vector3 c = faces[f].corners[quad_to_tris[t]];
                mesh.vertices[v * 3 + 0] = p.x + c.x;
                mesh.vertices[v * 3 + 1] = p.y + c.y;
                mesh.vertices[v * 3 + 2] = p.z + c.z;
                mesh.colors[v * 4 + 0] = cube.color.r * k;
                mesh.colors[v * 4 + 1] = cube.color.g * k;
                mesh.colors[v * 4 + 2] = cube.color.b * k;
                mesh.colors[v * 4 + 3] = cube.color.a;
            }
        }
    }

    mesh.vertexCount = v;
    mesh.triangleCount = v / 3;
    UploadMesh(&mesh, false);
    return mesh;
}
