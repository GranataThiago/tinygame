#pragma once
#include <stdlib.h>
#include <stdio.h>
#include <stdint.h>
#include "tinygame/tg_component.h"
#include "tinygame/tg_math.h"

#define TG_MAX_COMPONENTS 32

typedef struct tg_transform_t {
    tg_component_t base;
    tg_vector2_t position;
    tg_vector2_t scale;
    float rotation;
} tg_transform_t;

typedef struct tg_entity_t {
    tg_transform_t* transform;
    tg_component_t* components[TG_MAX_COMPONENTS];
    tg_component_t* component_map[TG_MAX_COMPONENT_TYPES];
    size_t component_count;
    uint8_t is_active;
} tg_entity_t;

int tg_entity_add_component(tg_entity_t* entity, tg_component_t* component);
void tg_entity_remove_component(tg_entity_t* entity, tg_component_type_t type);
tg_component_t* tg_entity_get_component(tg_entity_t* entity, tg_component_type_t type);
void tg_entity_destroy(tg_entity_t* entity);