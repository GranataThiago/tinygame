#include "tinygame/tg_math.h"

vector2_t Vector2Add(vector2_t a, vector2_t b){
    vector2_t result;
    result.x = a.x + b.x;
    result.y = a.y + b.y;
    return result;
};

vector2_t Vector2Subtract(vector2_t a, vector2_t b){
    vector2_t result;
    result.x = a.x - b.x;
    result.y = a.y - b.y;
    return result;
};

vector2_t Vector2Scale(vector2_t v, float s){
    vector2_t result;
    result.x = v.x * s;
    result.y = v.y * s;
    return result;
};

float Vector2Dot(vector2_t a, vector2_t b){

};