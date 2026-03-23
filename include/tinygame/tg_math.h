#pragma once

typedef struct tg_vector2_t{
    float x;
    float y;
} tg_vector2_t;

tg_vector2_t tg_vector2_add(tg_vector2_t a, tg_vector2_t b);
tg_vector2_t tg_vector2_subtract(tg_vector2_t a, tg_vector2_t b);
tg_vector2_t tg_vector2_scale(tg_vector2_t v, float s);
float tg_vector2_dot(tg_vector2_t a, tg_vector2_t b);