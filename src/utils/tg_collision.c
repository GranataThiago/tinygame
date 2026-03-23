#include <math.h>
#include "tinygame/components/tg_component_box_collider.h"
uint8_t tg_aabb_check(tg_vector2_t posA, int widthA, int heightA, tg_vector2_t posB, int widthB, int heightB) {
    return (posA.x < posB.x + widthB &&
            posA.x + widthA > posB.x &&
            posA.y < posB.y + heightB &&
            posA.y + heightA > posB.y) ? 1 : 0;
}

void tg_resolve_aabb(
    tg_entity_t* a, tg_component_box_collider_t* colliderA,
    tg_entity_t* b, tg_component_box_collider_t* colliderB
) {
    float leftA   = a->transform->position.x;
    float rightA  = leftA + colliderA->width;
    float topA    = a->transform->position.y;
    float bottomA = topA + colliderA->height;

    float leftB   = b->transform->position.x;
    float rightB  = leftB + colliderB->width;
    float topB    = b->transform->position.y;
    float bottomB = topB + colliderB->height;

    float overlapX = fminf(rightA, rightB) - fmaxf(leftA, leftB);
    float overlapY = fminf(bottomA, bottomB) - fmaxf(topA, topB);

    if (overlapX <= 0 || overlapY <= 0) {
        return;
    }

    if (overlapX < overlapY) {
        if (leftA < leftB) {
            a->transform->position.x -= overlapX;
        } else {
            a->transform->position.x += overlapX;
        }
    } else {
        if (topA < topB) {
            a->transform->position.y -= overlapY;
        } else {
            a->transform->position.y += overlapY;
        }
    }
}