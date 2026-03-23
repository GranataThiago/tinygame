#include <stdlib.h>
#include "pong_ball.h"
#include "tinygame/tg_app.h"
#include "tinygame/tg_entity.h"

static void pong_ball_update(tg_app_t* app, tg_component_t* self, tg_entity_t* entity, float dt) {
    (void)app;

    pong_ball_t* ball = (pong_ball_t*)self;
    entity->transform->position.x += ball->vx * dt;
    entity->transform->position.y += ball->vy * dt;
}

pong_ball_t* pong_ball_create(float vx, float vy) {
    pong_ball_t* ball = malloc(sizeof(pong_ball_t));
    if (!ball) {
        return NULL;
    }

    ball->base.type = PONG_COMPONENT_BALL;
    ball->base.start = NULL;
    ball->base.update = pong_ball_update;
    ball->base.render = NULL;
    ball->base.handle_event = NULL;
    ball->base.destroy = NULL;
    ball->base.is_active = 1;

    ball->vx = vx;
    ball->vy = vy;

    return ball;
}