#include "ui.h"
#include "cmath.h"

#include <assert.h>
#include <raylib.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#define BUTTON_PADDING 4
#define BUTTON_TEXT_MAX 127

ui_t *init_ui(Font font, float font_scale) {
    ui_t *ui = calloc(1, sizeof(ui_t));
    if (!ui)
        return NULL;
    ui->elements = calloc(MIN_UI_ELEMENTS, sizeof(ui_element_t));
    if (!ui->elements) {
        free(ui);
        return NULL;
    }
    ui->size = MIN_UI_ELEMENTS;
    ui->current_index = -1;
    ui->font_scale = font_scale;

    if (font.texture.id != 0)
        ui->font = font;
    else
        ui->font = GetFontDefault();

    return ui;
}

// Grow the array when the next slot would be out of range
static int ensure_capacity(ui_t *ui) {
    if (ui->current_index + 1 < ui->size)
        return 1;
    ui_element_t *ptr = realloc(ui->elements, sizeof(ui_element_t) * (ui->size + MIN_UI_ELEMENTS));
    if (!ptr)
        return 0;
    ui->elements = ptr;
    ui->size += MIN_UI_ELEMENTS;
    return 1;
}

static void draw_button(ui_element_t elem) {
    assert(elem.type == BUTTON);
    DrawRectangle(elem.b.x, elem.b.y, elem.b.width, elem.b.height,
                  elem.b.currrent_state == HOVERED ? GREEN : RAYWHITE);

    const float font_size = (float)elem.ui_root->font.baseSize * elem.ui_root->font_scale;
    const float spacing = 1.0f;
    const float max_width = (float)elem.b.width - 2 * BUTTON_PADDING;

    char buf[BUTTON_TEXT_MAX + 3];
    strncpy(buf, elem.b.text, BUTTON_TEXT_MAX);
    buf[BUTTON_TEXT_MAX] = '\0';

    // Crop and append ".." until the text fits
    if (MeasureTextEx(elem.ui_root->font, buf, font_size, spacing).x > max_width) {
        size_t len = strlen(buf);
        while (len > 0) {
            strcpy(buf + len, "..");
            if (MeasureTextEx(elem.ui_root->font, buf, font_size, spacing).x <= max_width)
                break;
            buf[--len] = '\0';
        }
        if (len == 0)
            strcpy(buf, "..");
    }

    // Center inside the button
    Vector2 size = MeasureTextEx(elem.ui_root->font, buf, font_size, spacing);
    Vector2 pos = {
        elem.b.x + (elem.b.width - size.x) / 2.0f,
        elem.b.y + (elem.b.height - size.y) / 2.0f,
    };
    DrawTextEx(elem.ui_root->font, buf, pos, font_size, spacing, BLACK);
}

bool handle_button_event(ui_element_t *elem, ui_event_t ev) {
    bool handled = false;
    switch (ev.type) {
        case MOUSE_HOVER:
            elem->b.currrent_state = HOVERED;
            handled = true;
            break;
        case MOUSE_MOVED:
            if (!point_in_rect(ev.mouse_coords,
                               (Rectangle){elem->b.x, elem->b.y, elem->b.width, elem->b.height}))
                elem->b.currrent_state = elem->b.default_state;
        default: break;
    }
    return handled;
}

static ui_element_t create_button(ui_t *ui, const char *id, int x, int y, int width, int height,
                                  const char *text) {
    ui_element_t el = {.id = id,
                       .ui_root = ui,
                       .draw_handler = draw_button,
                       .event_handler = handle_button_event,
                       .type = BUTTON};
    el.b = (button_t){x, y, width, height, text, NORMAL};
    return el;
}

void add_button(ui_t *ui, const char *id, int x, int y, int width, int height, const char *text) {
    assert(!ensure_capacity(ui));
    ui->elements[++ui->current_index] = create_button(ui, id, x, y, width, height, text);
}

bool handle_ui_event(const ui_t *ui, ui_event_t ev) {
    assert(ui);
    bool handled = false;
    for (int i = 0; i <= ui->current_index; ++i) {
        switch (ui->elements[i].type) {
            case BUTTON: {
                ui_element_t elem = ui->elements[i];
                if (ev.type == MOUSE_MOVED &&
                    point_in_rect(ev.mouse_coords,
                                  (Rectangle){elem.b.x, elem.b.y, elem.b.width, elem.b.height}))
                    ev.type = MOUSE_HOVER;
                handled = handle_button_event(&ui->elements[i], ev);
                break;
            }
        }
    }
    return handled;
}

void draw_ui(const ui_t *ui) {
    assert(ui);
    for (int i = 0; i <= ui->current_index; ++i) {
        switch (ui->elements[i].type) {
            case BUTTON: draw_button(ui->elements[i]); break;
        }
    }
}

void free_ui(ui_t *ui) {
    assert(ui);
    free(ui->elements);
    free(ui);
}
