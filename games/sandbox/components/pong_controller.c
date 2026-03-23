#include <stdlib.h>
#include "pong_controller.h"
#include "tinygame/tg_input.h"
#include "tinygame/tg_entity.h"
#include "tinygame/tg_app.h"
#include "tinygame/tg_logger.h"
#include "tinygame/components/tg_component_render.h"

pong_controller_t* pong_controller_create(int up_key, int down_key, float speed) {
    pong_controller_t* controller = malloc(sizeof(pong_controller_t));
    if (!controller) {
        return NULL;
    }

    controller->base.type = PONG_COMPONENT_CONTROLLER;
    controller->base.start = NULL;
    controller->base.update = pong_controller_update;
    controller->base.render = NULL;
    controller->base.handle_event = NULL;
    controller->base.destroy = NULL;
    controller->base.is_active = 1;

    controller->up_key = up_key;
    controller->down_key = down_key;
    controller->speed = speed;

    return controller;
}

static void pong_controller_update(tg_app_t* app, tg_component_t* self, tg_entity_t* entity, float dt) {
    pong_controller_t* controller = (pong_controller_t*)self;
    tg_transform_t* transform = entity->transform;
    
    if (tg_input_is_key_down(&app->input, controller->up_key)) {
        transform->position.y -= controller->speed * dt;
    }
    
    if (tg_input_is_key_down(&app->input, controller->down_key)) {
        transform->position.y += controller->speed * dt;
    }

    tg_component_render_t* render = (tg_component_render_t*)tg_entity_get_component(entity, TG_COMPONENT_RENDER);

    if (entity->transform->position.y > 580 - render->height) {
        entity->transform->position.y = 580 - render->height;
    }

    if (entity->transform->position.y < 10) {
        entity->transform->position.y = 10;
    }
}