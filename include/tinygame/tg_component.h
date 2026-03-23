#pragma once
#include <stdlib.h>
#include <stdint.h>

typedef enum {
    TG_COMPONENT_RENDER,
    TG_COMPONENT_RIGIDBODY,
    TG_COMPONENT_BOX_COLLIDER,
    TG_COMPONENT_CONTROLLER,
} tg_component_type_t;

typedef struct tg_component_t tg_component_t;
typedef struct tg_entity_t tg_entity_t;
typedef struct tg_renderer_t tg_renderer_t;

typedef struct tg_component_t {
    tg_component_type_t type;
    void (*start)(tg_component_t* self, tg_entity_t* entity);
    void (*update)(tg_component_t* self, tg_entity_t* entity, float dt);
    void (*render)(tg_renderer_t* renderer, tg_component_t* self, tg_entity_t* entity);
    void (*handle_event)(tg_component_t* self, tg_entity_t* entity, void* event);
    void (*destroy)(tg_component_t* self, tg_entity_t* entity);
    uint8_t is_active;
} tg_component_t;