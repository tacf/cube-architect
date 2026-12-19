#ifndef CUBE_ARCHITECT_UI_H
#define CUBE_ARCHITECT_UI_H

#include "raylib.h"
#define MIN_UI_ELEMENTS 64
#define UI_TEXT_MAX 64
#define UI_ID_MAX 64

typedef struct ui_t ui_t;
typedef struct ui_element_t ui_element_t;

typedef enum { BUTTON } ui_element_type_t;

typedef enum {
    MOUSE_PRESSED,
    MOUSE_RELEASED,
    MOUSE_MOVED,
    KEY_PRESSED,
    KEY_RELEASED,
} ui_event_type_t;

typedef enum {
    NORMAL,
    PRESSED,
    DISABLED,
    HOVERED,
} ui_element_state_t;

typedef struct {
    ui_event_type_t type;
    Vector2 mouse_coords; /* currrent mouse (x, y) coords */
} ui_event_t;

typedef struct {
    int x;
    int y;
    int width;
    int height;
    char text[UI_TEXT_MAX];
    ui_element_state_t default_state;
    ui_element_state_t currrent_state;
    Color color;
    Color hover_color;
} button_t;

struct ui_element_t {
    char id[UI_ID_MAX];
    ui_t *ui_root;
    void (*ui_action_callback)(void *user_data, ui_element_t *elem);
    void *user_data;
    bool (*event_handler)(ui_element_t *elem, ui_event_t ev);
    void (*draw_handler)(ui_element_t elem);
    ui_element_type_t type;
    union {
        button_t b;
    };
};

struct ui_t {
    int size;
    int current_index;
    Font font;
    float font_scale;
    ui_element_t *elements;
};

ui_t *init_ui(Font font, float font_scale);

void add_button(ui_t *ui, const char *id, int x, int y, int width, int height, const char *text,
                Color c);

/* Call `cb(user_data, elem)` when the element with this id performs an action that
 * feeds back into the game.
 */
void ui_set_callback(ui_t *ui, const char *id, void (*cb)(void *user_data, ui_element_t *elem),
                     void *user_data);

bool handle_ui_event(const ui_t *ui, const ui_event_t ev);

void draw_ui(const ui_t *ui);

void deinit_ui(ui_t *ui);

#endif
