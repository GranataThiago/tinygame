#pragma once
#include "tinygame/tg_entity.h"
#include "tinygame/tg_event.h"

typedef struct tg_component_box_collider_t tg_component_box_collider_t;

typedef void (*tg_collision_callback_t)(
    tg_app_t* app,
    tg_entity_t* self,
    tg_entity_t* other
);

typedef struct tg_component_box_collider_t {
    tg_component_t base;
    int width;
    int height;
    uint8_t is_trigger;
    tg_collision_callback_t on_collision;
} tg_component_box_collider_t;

tg_component_box_collider_t* tg_component_box_collider_create(int width, int height, uint8_t is_trigger);
static void tg_component_box_collider_handle_event(tg_component_t* self, tg_entity_t* entity, tg_event_t* event);
