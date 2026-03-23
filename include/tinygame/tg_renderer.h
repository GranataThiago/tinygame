#pragma once
#include <stdint.h>

typedef struct tg_renderer_t tg_renderer_t;

void tg_renderer_clear(tg_renderer_t* renderer);
void tg_renderer_present(tg_renderer_t* renderer);
void tg_renderer_set_draw_color(tg_renderer_t* renderer, uint8_t r, uint8_t g, uint8_t b, uint8_t a);
void tg_renderer_fill_rect(tg_renderer_t* renderer, int x, int y, int w, int h);
void tg_renderer_destroy(tg_renderer_t* renderer);