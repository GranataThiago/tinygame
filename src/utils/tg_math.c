#include "tinygame/tg_math.h"

tg_vector2_t tg_vector2_add(tg_vector2_t a, tg_vector2_t b){
    tg_vector2_t result;
    result.x = a.x + b.x;
    result.y = a.y + b.y;
    return result;
};

tg_vector2_t tg_vector2_subtract(tg_vector2_t a, tg_vector2_t b){
    tg_vector2_t result;
    result.x = a.x - b.x;
    result.y = a.y - b.y;
    return result;
};

tg_vector2_t tg_vector2_scale(tg_vector2_t v, float s){
    tg_vector2_t result;
    result.x = v.x * s;
    result.y = v.y * s;
    return result;
};

float tg_vector2_dot(tg_vector2_t a, tg_vector2_t b){
    return a.x * b.x + a.y * b.y;
};

int tg_rand_range(int min, int max){
    return min + rand() % (max - min + 1);
};

float tg_rand_rangef(float min, float max){
    return min + ((float)rand() / (float)RAND_MAX) * (max - min);
};