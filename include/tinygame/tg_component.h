#pragma once
#include <stdlib.h>
#include <stdint.h>
#include "tinygame/tg_event.h"

typedef uint32_t tg_component_type_t;

#define TG_COMPONENT_RENDER        1
#define TG_COMPONENT_RIGIDBODY     2
#define TG_COMPONENT_BOX_COLLIDER  3
#define TG_COMPONENT_USER_START    33
#define TG_MAX_COMPONENT_TYPES 64

typedef struct tg_app_t tg_app_t;
typedef struct tg_component_t tg_component_t;
typedef struct tg_entity_t tg_entity_t;
typedef struct tg_renderer_t tg_renderer_t;

typedef struct tg_component_t {
    tg_component_type_t type;
    void (*start)(tg_component_t* self, tg_entity_t* entity);
    void (*update)(tg_app_t* app, tg_component_t* self, tg_entity_t* entity, float dt);
    void (*render)(tg_renderer_t* renderer, tg_component_t* self, tg_entity_t* entity);
    void (*handle_event)(tg_component_t* self, tg_entity_t* entity, tg_event_t* event);
    void (*destroy)(tg_component_t* self, tg_entity_t* entity);
    uint8_t is_active;
} tg_component_t;