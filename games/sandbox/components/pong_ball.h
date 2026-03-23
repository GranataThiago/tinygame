#pragma once

#include "tinygame/tg_component.h"

#define PONG_COMPONENT_BALL (TG_COMPONENT_USER_START + 1)

typedef struct pong_ball_t {
    tg_component_t base;
    float vx;
    float vy;
} pong_ball_t;

pong_ball_t* pong_ball_create(float vx, float vy);