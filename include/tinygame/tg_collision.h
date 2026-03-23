#pragma once
#include "tinygame/tg_entity.h"
#include "tinygame/tg_collision.h"

uint8_t tg_aabb_check(tg_vector2_t posA, int widthA, int heightA, tg_vector2_t posB, int widthB, int heightB);
void tg_resolve_aabb(
    tg_entity_t* a, tg_component_box_collider_t* colliderA,
    tg_entity_t* b, tg_component_box_collider_t* colliderB
);