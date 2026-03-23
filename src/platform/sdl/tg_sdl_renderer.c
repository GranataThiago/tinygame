#include <SDL2/SDL.h>
#include <stdlib.h>
#include "tinygame/tg_renderer.h"
#include "tinygame/tg_window.h"

struct tg_renderer_t {
    SDL_Renderer* handle;
};

void tg_renderer_destroy(tg_renderer_t* renderer) {
    if (!renderer) return;
    SDL_DestroyRenderer(renderer->handle);
    free(renderer);
}

void tg_renderer_set_draw_color(tg_renderer_t* renderer, uint8_t r, uint8_t g, uint8_t b, uint8_t a) {
    if (!renderer) return;
    SDL_SetRenderDrawColor(renderer->handle, r, g, b, a);
}

void tg_renderer_clear(tg_renderer_t* renderer) {
    if (!renderer) return;
    SDL_RenderClear(renderer->handle);
}

void tg_renderer_present(tg_renderer_t* renderer) {
    if (!renderer) return;
    SDL_RenderPresent(renderer->handle);
}

void tg_renderer_fill_rect(tg_renderer_t* renderer, const tg_rect_t* rect) {
    if (!renderer) return;
    SDL_Rect sdl_rect = { rect->x, rect->y, rect->w, rect->h };
    SDL_RenderFillRect(renderer->handle, &sdl_rect);
}