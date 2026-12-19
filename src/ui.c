#include "ui.h"
#include "cmath.h"
#include <stdio.h>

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
    int selected_border_size = 0;
    if (elem.b.currrent_state == HOVERED) {
        selected_border_size = 6;
        DrawRectangle(elem.b.x, elem.b.y, elem.b.width, elem.b.height, BLACK);
    }
    DrawRectangle(elem.b.x + (selected_border_size / 2), elem.b.y + (selected_border_size / 2),
                  elem.b.width - selected_border_size, elem.b.height - selected_border_size,
                  elem.b.color);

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

static bool button_contains(const ui_element_t *elem, Vector2 point) {
    return point_in_rect(point, (Rectangle){elem->b.x, elem->b.y, elem->b.width, elem->b.height});
}

bool handle_button_event(ui_element_t *elem, ui_event_t ev) {
    bool handled = false;
    switch (ev.type) {
        case MOUSE_PRESSED:
            if (button_contains(elem, ev.mouse_coords)) {
                if (elem->ui_action_callback)
                    elem->ui_action_callback(elem->user_data, elem);
                handled = true;
            }
            break;
        case MOUSE_MOVED:
            if (button_contains(elem, ev.mouse_coords)) {
                elem->b.currrent_state = HOVERED;
                handled = true;
            } else {
                elem->b.currrent_state = elem->b.default_state;
            }
            break;
        default: break;
    }
    return handled;
}

static ui_element_t create_button(ui_t *ui, const char *id, int x, int y, int width, int height,
                                  const char *text, Color c) {
    ui_element_t el = {.ui_root = ui,
                       .draw_handler = draw_button,
                       .event_handler = handle_button_event,
                       .type = BUTTON};
    el.b = (button_t){x, y, width, height, .default_state = NORMAL, .color = c};
    snprintf(el.id, sizeof(el.id), "%s", id);
    snprintf(el.b.text, sizeof(el.b.text), "%s", text);
    return el;
}

void add_button(ui_t *ui, const char *id, int x, int y, int width, int height, const char *text,
                Color c) {
    assert(!ensure_capacity(ui));
    ui->elements[++ui->current_index] = create_button(ui, id, x, y, width, height, text, c);
}

void ui_set_callback(ui_t *ui, const char *id, void (*cb)(void *user_data, ui_element_t *elem),
                     void *user_data) {
    assert(ui);
    for (int i = 0; i <= ui->current_index; ++i) {
        if (strcmp(ui->elements[i].id, id) == 0) {
            ui->elements[i].ui_action_callback = cb;
            ui->elements[i].user_data = user_data;
            return;
        }
    }
}

bool handle_ui_event(const ui_t *ui, ui_event_t ev) {
    assert(ui);
    bool handled = false;
    for (int i = 0; i <= ui->current_index; ++i) {
        switch (ui->elements[i].type) {
            case BUTTON: handled = handle_button_event(&ui->elements[i], ev) || handled; break;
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

void deinit_ui(ui_t *ui) {
    assert(ui);
    free(ui->elements);
    free(ui);
}
