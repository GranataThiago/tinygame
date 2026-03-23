#include "tinygame/tg_collision.h"

uint8_t tg_aabb_check(tg_vector2_t posA, int widthA, int heightA, tg_vector2_t posB, int widthB, int heightB) {
    return (posA.x < posB.x + widthB &&
            posA.x + widthA > posB.x &&
            posA.y < posB.y + heightB &&
            posA.y + heightA > posB.y) ? 1 : 0;
}