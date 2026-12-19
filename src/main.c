#include "crumbline.h"
#include "grid.h"
#include "raylib.h"
#include "raymath.h"
#include "rcamera.h"
#include "rlgl.h"
#include "ui.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>

#ifdef __EMSCRIPTEN__
#include <emscripten.h>
#endif

typedef struct {
    Camera3D camera;
    Grid grid;
    Font font;
    float font_scale;
    ui_t *ui;
    Color cube_tool_color;
} Game;

static const float half_side = SIDE * 0.5f;

static Font load_font(void) {
    int latin[0x7f - 0x20 + 0x180 - 0xa0];
    int count = 0;
    for (int c = 0x20; c < 0x7f; ++c)
        latin[count++] = c;
    for (int c = 0xa0; c < 0x180; ++c)
        latin[count++] = c;

    // Crumbline's 10 px em occupies 11 px including line metrics.
    Font font = LoadFontFromMemory(".ttf", crumbline, sizeof crumbline, 11, latin, count);
    if (!font.texture.id || font.texture.id == GetFontDefault().texture.id)
        return (Font){0};
    SetTextureFilter(font.texture, TEXTURE_FILTER_POINT);
    font.baseSize = 11;
    return font;
}

static void orbit(Camera3D *camera) {
    float step = 0.5f * PI * GetFrameTime();
    float yaw = (IsKeyDown(KEY_RIGHT) - IsKeyDown(KEY_LEFT)) * step;
    float pitch = (IsKeyDown(KEY_UP) - IsKeyDown(KEY_DOWN)) * step;
    if (IsMouseButtonDown(MOUSE_BUTTON_RIGHT) && !IsMouseButtonPressed(MOUSE_BUTTON_RIGHT)) {
        Vector2 delta = GetMouseDelta();
        yaw += delta.x * (PI / 720);
        pitch -= delta.y * (PI / 720);
    }
    if (yaw != 0)
        CameraYaw(camera, yaw, true);
    if (pitch != 0) {
        Vector3 p = camera->position, t = camera->target;
        float elevation = atan2f(p.y - t.y, hypotf(p.x - t.x, p.z - t.z));
        float limit = 85 * DEG2RAD;
        float tilt = fminf(limit - elevation, fmaxf(-limit - elevation, pitch));
        CameraPitch(camera, -tilt, true, true, false);
    }
}

static void draw_cell(int index, Color color) {
    Vector3 p = cell_corner(index);
    DrawCube((Vector3){p.x + 0.5f, p.y + 0.5f, p.z + 0.5f}, 1, 1, 1, color);
}

static bool quit_requested() {
    bool quit = IsKeyDown(KEY_ESCAPE);
#ifndef __EMSCRIPTEN__
    quit = quit || WindowShouldClose();
#endif
    if (quit) {
#ifdef __EMSCRIPTEN__
        emscripten_cancel_main_loop();
#endif
        return true;
    }
    return false;
}

static void frame(void *context) {
    Game *game = context;

    if (quit_requested()) {
        free_ui(game->ui);
        game->ui = NULL;
        if (game->font.texture.id)
            UnloadFont(game->font);
        CloseWindow();
        return;
    }

    // Fit the grid's bounding sphere along the shorter viewport axis.
    float width = fmaxf(1, GetScreenWidth());
    float height = fmaxf(1, GetScreenHeight());
    game->camera.fovy = SIDE * sqrtf(3) * 1.05f * fmaxf(1, height / width);
    orbit(&game->camera);

    if (!Vector2Equals(GetMouseDelta(), Vector2Zero())) {
        handle_ui_event(game->ui,
                        (ui_event_t){.mouse_coords = GetMousePosition(), .type = MOUSE_MOVED});
    }

    bool ui_clicked = IsMouseButtonPressed(MOUSE_BUTTON_LEFT) &&
                      handle_ui_event(game->ui, (ui_event_t){.mouse_coords = GetMousePosition(),
                                                             .type = MOUSE_PRESSED});

    Ray ray = GetScreenToWorldRay(GetMousePosition(), game->camera);
    int preview = pick_placement(&game->grid, ray);
    if (preview != NO_CELL && !ui_clicked && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        game->grid.cells[preview] = (Cube){true, game->cube_tool_color};
        preview = NO_CELL;
    }

    BeginDrawing();
    ClearBackground(SKYBLUE);
    BeginMode3D(game->camera);
    rlPushMatrix();
    rlTranslatef(half_side, 0, half_side);
    DrawGrid(SIDE, 1);
    rlPopMatrix();
    for (int i = 0; i < CELL_COUNT; ++i) {
        Cube cube = game->grid.cells[i];
        if (cube.occupied)
            draw_cell(i, cube.color);
    }
    if (preview != NO_CELL)
        draw_cell(preview, GREEN);
    EndMode3D();
    DrawTextEx(game->font, TextFormat("FPS: %d", GetFPS()), (Vector2){.x = 5, .y = 5},
               game->font.baseSize * game->font_scale, 2, RAYWHITE);
    draw_ui(game->ui);
    EndDrawing();
}

static bool init_window(void) {
    unsigned flags = FLAG_WINDOW_RESIZABLE;
    const char *title = "Cube Architect";
    const int width = 1280;
    const int height = 720;
    const int targetFps = 60;

#ifndef __EMSCRIPTEN__
    flags |= FLAG_WINDOW_HIGHDPI;
#endif

    SetConfigFlags(flags);
    InitWindow(width, height, title);

    if (!IsWindowReady())
        return false;

#ifndef __EMSCRIPTEN__
    SetWindowMinSize(width, height);
    SetTargetFPS(targetFps);
#endif

    SetExitKey(KEY_NULL);

    return true;
}

static void on_button_clicked(void *user_data, ui_element_t *elem) {
    Game *game = user_data;
    if (strcmp("palette_cube_white", elem->id) == 0)
        game->cube_tool_color = RAYWHITE;
    if (strcmp("palette_cube_red", elem->id) == 0)
        game->cube_tool_color = RED;
    if (strcmp("palette_cube_green", elem->id) == 0)
        game->cube_tool_color = GREEN;
    if (strcmp("palette_cube_blue", elem->id) == 0)
        game->cube_tool_color = BLUE;
}

static void init_game(Game *game) {
    game->font = load_font();
    game->font_scale = 2.0f;

    game->ui = init_ui(game->font, game->font_scale);
    if (game->ui) {
        int button_height = 50;
        int button_spacing = 5;
        int button_width = 75;
        add_button(game->ui, "palette_cube_white", button_height, button_height, button_width,
                   button_height, "White", RAYWHITE);
        ui_set_callback(game->ui, "palette_cube_white", on_button_clicked, game);
        add_button(game->ui, "palette_cube_red", button_height, button_height * 2 + button_spacing,
                   button_width, button_height, "Red", RED);
        ui_set_callback(game->ui, "palette_cube_red", on_button_clicked, game);
        add_button(game->ui, "palette_cube_green", button_height,
                   button_height * 3 + button_spacing * 2, button_width, button_height, "Green",
                   GREEN);
        ui_set_callback(game->ui, "palette_cube_green", on_button_clicked, game);
        add_button(game->ui, "palette_cube_blue", button_height,
                   button_height * 4 + button_spacing * 3, button_width, button_height, "Blue",
                   BLUE);
        ui_set_callback(game->ui, "palette_cube_blue", on_button_clicked, game);
    }

    game->cube_tool_color = RAYWHITE;

    float eye = half_side * (1.0f + sqrtf(3.0f));

    game->camera = (Camera3D){.position = {eye, eye, eye},
                              .target = {half_side, half_side, half_side},
                              .up = {0, 1, 0},
                              .projection = CAMERA_ORTHOGRAPHIC};

    game->grid.cells[0] = (Cube){true, RAYWHITE};
}

static void run_game(Game *game) {
#ifdef __EMSCRIPTEN__
    emscripten_set_main_loop_arg(frame, game, 0, 0);
#else
    while (IsWindowReady())
        frame(game);
#endif
}

int main(void) {
    static Game game;

    if (!init_window())
        return EXIT_FAILURE;

    init_game(&game);
    run_game(&game);

    return EXIT_SUCCESS;
}
