#ifndef CUBE_ARCHITECT_UI_H
#define CUBE_ARCHITECT_UI_H

#include "cmath.h"
#include "raylib.h"
#define MIN_UI_ELEMENTS 64
#define UI_TEXT_MAX 64
#define UI_ID_MAX 64

typedef struct UI UI;
typedef struct UIElement UIElement;

typedef enum { BUTTON } ui_element_type_t;

typedef enum {
    MOUSE_PRESSED,
    MOUSE_RELEASED,
    MOUSE_MOVED,
    KEY_PRESSED,
    KEY_RELEASED,
} UIEvent;

typedef enum {
    NORMAL,
    PRESSED,
    DISABLED,
    HOVERED,
} UIElementState;

typedef struct {
    UIEvent type;
    Vector2 mouse_coords; /* currrent mouse (x, y) coords */
} ui_event_t;

typedef struct {
    Rect bounds;
    char text[UI_TEXT_MAX];
    UIElementState default_state;
    UIElementState currrent_state;
    Color color;
    Color hover_color;
} Button;

struct UIElement {
    char id[UI_ID_MAX];
    UI *ui_root;
    void (*ui_action_callback)(void *user_data, UIElement *elem);
    void *user_data;
    bool (*event_handler)(UIElement *elem, ui_event_t ev);
    void (*draw_handler)(UIElement elem);
    ui_element_type_t type;
    union {
        Button b;
    };
};

struct UI {
    int size;
    int current_index;
    Font font;
    float font_scale;
    UIElement *elements;
};

UI *init_ui(Font font, float font_scale);

void add_button(UI *ui, const char *id, Rect bounds, const char *text, Color c);

/* Call `cb(user_data, elem)` when the element with this id performs an action that
 * feeds back into the game.
 */
void ui_set_callback(UI *ui, const char *id, void (*cb)(void *user_data, UIElement *elem),
                     void *user_data);

bool handle_ui_event(const UI *ui, const ui_event_t ev);

void draw_ui(const UI *ui);

void deinit_ui(UI *ui);

#endif
