#pragma once
#include "tinygame/tg_entity.h"

typedef enum Renderer {
    TG_RENDER_MODE_RECT,
    TG_RENDER_MODE_TEXTURE
} tg_render_mode_t;

// Super important -> tg_component_t must be the first member of tg_component_render_t for proper casting to work.
// Otherwise when we cast tg_component_t* to tg_component_render_t* in the render function, we will get incorrect memory access and potential crashes.
typedef struct Component {
    tg_component_t base;
    tg_render_mode_t mode;
    int width;
    int height;

    union {
        struct {
            uint8_t r, g, b, a;
        } rect;
    };
} tg_component_render_t;

tg_component_render_t* tg_component_render_create(tg_render_mode_t mode, int width, int height);
static void tg_component_render_start(tg_component_t* self, tg_entity_t* entity);
static void tg_component_render_update(tg_component_t* self, tg_entity_t* entity, float dt);
static void tg_component_render_render(tg_renderer_t* renderer, tg_component_t* self, tg_entity_t* entity);
static void tg_component_render_handle_event(tg_component_t* self, tg_entity_t* entity, void* event);
static void tg_component_render_destroy(tg_component_t* self, tg_entity_t* entity);