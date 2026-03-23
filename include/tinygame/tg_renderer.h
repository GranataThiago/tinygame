#pragma once
#include <stdint.h>

typedef struct tg_renderer_t tg_renderer_t;

typedef struct tg_rect_t {
    int x, y, w, h;
} tg_rect_t;

void tg_renderer_clear(tg_renderer_t* renderer);
void tg_renderer_present(tg_renderer_t* renderer);
void tg_renderer_set_draw_color(tg_renderer_t* renderer, uint8_t r, uint8_t g, uint8_t b, uint8_t a);
void tg_renderer_fill_rect(tg_renderer_t* renderer, const tg_rect_t* rect);
void tg_renderer_destroy(tg_renderer_t* renderer);