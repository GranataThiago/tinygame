#pragma once
#include "tinygame/tg_entity.h"

typedef enum {
    TG_RENDER_MODE_RECT,
    TG_RENDER_MODE_TEXTURE
} tg_render_mode_t;

typedef struct tg_component_render_t {
    tg_render_mode_t mode;
    tg_component_t base;
    int width;
    int height;

    union {
        struct {
            uint8_t r, g, b, a;
        } rect;

        struct {
        } sprite;
    };
} tg_component_render_t;

tg_component_render_t* tg_component_render_create(tg_render_mode_t mode, int width, int height);
static void tg_component_render_start(tg_component_t* self, tg_entity_t* entity);
static void tg_component_render_update(tg_component_t* self, tg_entity_t* entity, float dt);
static void tg_component_render_render(tg_component_t* self, tg_entity_t* entity);
static void tg_component_render_handle_event(tg_component_t* self, tg_entity_t* entity, void* event);
static void tg_component_render_destroy(tg_component_t* self, tg_entity_t* entity);