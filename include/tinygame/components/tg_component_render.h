#pragma once
#include "tinygame/tg_entity.h"
#include "tinygame/tg_event.h"

typedef enum tg_render_mode_t {
    TG_RENDER_MODE_RECT,
    TG_RENDER_MODE_TEXTURE
} tg_render_mode_t;

// Super important -> tg_component_t must be the first member of tg_component_render_t for proper casting to work.
// Something like this happens in the memory layout:
// [tg_component_t fields][tg_component_render_t fields]
// If tg_component_t is not the first member, then when we cast to tg_component_render_t*, we will be reading the wrong memory locations for the tg_component_t fields, which can lead to undefined behavior.
typedef struct tg_component_render_t {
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
static void tg_component_render_update(tg_app_t* app, tg_component_t* self, tg_entity_t* entity, float dt);
static void tg_component_render_render(tg_renderer_t* renderer, tg_component_t* self, tg_entity_t* entity);
static void tg_component_render_handle_event(tg_component_t* self, tg_entity_t* entity, tg_event_t* event);
static void tg_component_render_destroy(tg_component_t* self, tg_entity_t* entity);