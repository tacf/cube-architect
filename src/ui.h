#ifndef CUBE_ARCHITECT_UI_H
#define CUBE_ARCHITECT_UI_H

#include "raylib.h"
#define MIN_UI_ELEMENTS 64

typedef struct {
    int x;
    int y;
    int width;
    int height;
    const char *text;
} button_t;

typedef enum {
    BUTTON
} ui_element_type_t;

typedef void (*callback_ui)();

typedef struct {
    const char *id;
    
    ui_element_type_t type;
    union {
        button_t b;
    };
} ui_element_t;

typedef struct {
    int size;
    int current_index;
    Font font;
    float font_scale;
    ui_element_t *elements;
} ui_t;

ui_t* init_ui(Font font, float font_scale);

void add_button(ui_t *ui, const char *id, int x, int y, int width, int height, const char *text);

void draw_ui(const ui_t *ui);

void free_ui(ui_t *ui);

#endif