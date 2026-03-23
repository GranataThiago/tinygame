#pragma once

#include <stdlib.h>
#include <stdint.h>
#include "tg_platform.h"
#include "tg_entity.h"
#include "tg_input.h"
#include <time.h>

typedef struct tg_app_t {
    tg_platform_t* platform;
    tg_entity_t** entities;
    tg_input_t input;
    size_t entity_count;
    size_t entity_capacity;
    uint8_t is_running;
} tg_app_t;

tg_app_t* tg_app_init(const char* title, int width, int height);
tg_entity_t* tg_app_create_entity(tg_app_t* app);
int tg_app_add_entity(tg_app_t* app, tg_entity_t* entity);
void tg_app_run(tg_app_t* app);
void tg_input_begin_frame(tg_input_t* input);
void tg_app_update(tg_app_t* app, float dt);
void tg_app_physics_update(tg_app_t* app, float dt);
void tg_app_render(tg_app_t* app);
void tg_app_handle_events(tg_app_t* app);
void tg_app_cleanup(tg_app_t* app);