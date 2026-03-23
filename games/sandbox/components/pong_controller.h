#pragma once

#include "tinygame/tg_component.h"

#define PONG_COMPONENT_CONTROLLER (TG_COMPONENT_USER_START + 1)

typedef struct pong_controller_t {
    tg_component_t base;
    int up_key;
    int down_key;
    float speed;
} pong_controller_t;

pong_controller_t* pong_controller_create(int up_key, int down_key, float speed);
static void pong_controller_update(tg_app_t* app, tg_component_t* self, tg_entity_t* entity, float dt);