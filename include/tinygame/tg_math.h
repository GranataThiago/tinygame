#pragma once

typedef struct Vector2{
    float x;
    float y;
} vector2_t;

vector2_t Vector2Add(vector2_t a, vector2_t b);
vector2_t Vector2Subtract(vector2_t a, vector2_t b);
vector2_t Vector2Scale(vector2_t v, float s);
float Vector2Dot(vector2_t a, vector2_t b);