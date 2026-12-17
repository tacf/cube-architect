#ifndef CUBE_ARCHITECT_UI_H
#define CUBE_ARCHITECT_UI_H

#include "raylib.h"
#define MIN_UI_ELEMENTS 64

struct Button {
    int x;
    int y;
    int width;
    int height;
    const char *text;
};

typedef enum {
    BUTTON
} UIElementType;

typedef struct {
    const char *id;
    UIElementType type;
    union {
        struct Button b;
    };
} UIElement;

typedef struct {
    int size;
    int current_index;
    Font font;
    float font_scale;
    UIElement *elements;
} ui_t;

ui_t* init_ui(Font font, float font_scale);

void add_button(ui_t *ui, const char *id, int x, int y, int width, int height, const char *text);

void draw_ui(const ui_t *ui);

void free_ui(ui_t *ui);

#endif