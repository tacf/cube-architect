#include "ui.h"

#include <assert.h>
#include <raylib.h>
#include <stdlib.h>
#include <string.h>

#define BUTTON_PADDING 4
#define BUTTON_TEXT_MAX 127

ui_t *init_ui(Font font, float font_scale) {
    ui_t *ui = calloc(1, sizeof(ui_t));
    if (!ui) return NULL;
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
    if (ui->current_index + 1 < ui->size) return 1;
    ui_element_t *ptr = realloc(ui->elements, sizeof(ui_element_t) * (ui->size + MIN_UI_ELEMENTS));
    if (!ptr) return 0;
    ui->elements = ptr;
    ui->size += MIN_UI_ELEMENTS;
    return 1;
}

static ui_element_t create_button(const char *id, int x, int y, int width, int height, const char *text) {
    ui_element_t el = { .id = id, .type = BUTTON };
    el.b = (button_t){ x, y, width, height, text };
    return el;
}

void add_button(ui_t *ui, const char *id, int x, int y, int width, int height, const char *text) {
    if (!ensure_capacity(ui)) return;
    ui->elements[++ui->current_index] = create_button(id, x, y, width, height, text);
}

static void draw_button(ui_t ui, ui_element_t elem){
    assert(elem.type == BUTTON);
    DrawRectangle(elem.b.x, elem.b.y, elem.b.width, elem.b.height, RAYWHITE);

    const float font_size = (float)ui.font.baseSize * ui.font_scale;
    const float spacing = 1.0f;
    const float max_width = (float)elem.b.width - 2 * BUTTON_PADDING;

    char buf[BUTTON_TEXT_MAX + 3];
    strncpy(buf, elem.b.text, BUTTON_TEXT_MAX);
    buf[BUTTON_TEXT_MAX] = '\0';

    // Crop and append ".." until the text fits
    if (MeasureTextEx(ui.font, buf, font_size, spacing).x > max_width) {
        size_t len = strlen(buf);
        while (len > 0) {
            strcpy(buf + len, "..");
            if (MeasureTextEx(ui.font, buf, font_size, spacing).x <= max_width) break;
            buf[--len] = '\0';
        }
        if (len == 0) strcpy(buf, "..");
    }

    // Center inside the button
    Vector2 size = MeasureTextEx(ui.font, buf, font_size, spacing);
    Vector2 pos = {
        elem.b.x + (elem.b.width - size.x) / 2.0f,
        elem.b.y + (elem.b.height - size.y) / 2.0f,
    };
    DrawTextEx(ui.font, buf, pos, font_size, spacing, BLACK);
}

void draw_ui(const ui_t *ui) {
    if (!ui) return;
    for (int i = 0; i <= ui->current_index; ++i) {
        switch (ui->elements[i].type) {
        case BUTTON: draw_button(*ui, ui->elements[i]); break;
        }
    }
}

void free_ui(ui_t *ui) {
    if (!ui) return;
    free(ui->elements);
    free(ui);
}
