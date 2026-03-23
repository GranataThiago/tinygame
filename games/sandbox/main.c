#include <stdio.h>
#include "tinygame/tg_app.h"
#include "tinygame/tg_logger.h"
#include "tinygame/tg_entity.h"
#include "tinygame/components/tg_component_render.h"
#include "tinygame/components/tg_component_box_collider.h"
#include "components/pong_controller.h"
#include "components/pong_ball.h"

const char* WINDOW_TITLE = "Pong";
const int SCREEN_WIDTH = 800;
const int SCREEN_HEIGHT = 600;
const int BORDERS_OFFSET = 40;

static tg_entity_t* g_wall_top = NULL;
static tg_entity_t* g_wall_bottom = NULL;
static tg_entity_t* g_goal_left = NULL;
static tg_entity_t* g_goal_right = NULL;

static void pong_ball_on_collision(tg_app_t* app, tg_entity_t* self, tg_entity_t* other) {
    (void)app;

    pong_ball_t* ball = (pong_ball_t*)tg_entity_get_component(self, PONG_COMPONENT_BALL);
    tg_component_box_collider_t* self_collider =
        (tg_component_box_collider_t*)tg_entity_get_component(self, TG_COMPONENT_BOX_COLLIDER);
    tg_component_box_collider_t* other_collider =
        (tg_component_box_collider_t*)tg_entity_get_component(other, TG_COMPONENT_BOX_COLLIDER);

    if (!ball || !self_collider || !other_collider) {
        return;
    }

    float self_x = self->transform->position.x;
    float self_y = self->transform->position.y;
    float self_w = (float)self_collider->width;
    float self_h = (float)self_collider->height;

    float other_x = other->transform->position.x;
    float other_y = other->transform->position.y;
    float other_w = (float)other_collider->width;
    float other_h = (float)other_collider->height;

    if (other == g_goal_left || other == g_goal_right) {
        self->transform->position = (tg_vector2_t){SCREEN_WIDTH / 2.0f - self_w / 2.0f, SCREEN_HEIGHT / 2.0f - self_h / 2.0f};

        ball->vx = (ball->vx < 0.0f) ? 3.0f : -3.0f;
        ball->vy = tg_rand_rangef(-2.0f, 2.0f);
        return;
    }

    if (other == g_wall_top) {
        ball->vy *= -1.0f;
        self->transform->position.y = other_y + other_h;
        return;
    }

    if (other == g_wall_bottom) {
        ball->vy *= -1.0f;
        self->transform->position.y = other_y - self_h;
        return;
    }

    {
        float paddle_center = other_y + other_h * 0.5f;
        float ball_center = self_y + self_h * 0.5f;
        float offset = (ball_center - paddle_center) / (other_h * 0.5f);

        if (offset < -1.0f) offset = -1.0f;
        if (offset >  1.0f) offset =  1.0f;

        if (self_x < other_x) {
            self->transform->position.x = other_x - self_w;
            ball->vx = -ball->vx;
            if (ball->vx > 0.0f) {
                ball->vx = -ball->vx;
            }
        } else {
            self->transform->position.x = other_x + other_w;
            ball->vx = -ball->vx;
            if (ball->vx < 0.0f) {
                ball->vx = -ball->vx;
            }
        }

        ball->vy = offset * 4.0f;
    }
}


int main(int argc, char* argv[]) {
    (void)argc;
    (void)argv;

    tg_app_t* app = tg_app_init(WINDOW_TITLE, SCREEN_WIDTH, SCREEN_HEIGHT);
    if (!app) {
        tg_log("Failed to initialize application\n");
        return 1;
    }

    tg_component_render_t* ball_render = tg_component_render_create(TG_RENDER_MODE_RECT, 16, 16);
    tg_component_box_collider_t* ball_collider = tg_component_box_collider_create(16, 16, 0);
    pong_ball_t* ball_component = pong_ball_create(3, 2);
    ball_collider->on_collision = pong_ball_on_collision;

    tg_entity_t* ball = tg_app_create_entity(app);
    ball->transform->position = (tg_vector2_t){SCREEN_WIDTH / 2 - 8, SCREEN_HEIGHT / 2 - 8};
    tg_entity_add_component(ball, (tg_component_t*)ball_render);
    tg_entity_add_component(ball, (tg_component_t*)ball_collider);
    tg_entity_add_component(ball, (tg_component_t*)ball_component);

    tg_component_render_t* paddle_player_render = tg_component_render_create(TG_RENDER_MODE_RECT, 64, 96);
    tg_component_box_collider_t* paddle_player_collider = tg_component_box_collider_create(64, 96, 0);
    pong_controller_t* paddle_player_controller = pong_controller_create('w', 's', 3);

    tg_entity_t* paddle_player = tg_app_create_entity(app);
    paddle_player->transform->position = (tg_vector2_t){BORDERS_OFFSET, SCREEN_HEIGHT / 2 - 48};
    tg_entity_add_component(paddle_player, (tg_component_t*)paddle_player_controller);
    tg_entity_add_component(paddle_player, (tg_component_t*)paddle_player_render);
    tg_entity_add_component(paddle_player, (tg_component_t*)paddle_player_collider);

    tg_component_render_t* paddle_enemy_render = tg_component_render_create(TG_RENDER_MODE_RECT, 64, 96);
    tg_component_box_collider_t* paddle_enemy_collider = tg_component_box_collider_create(64, 96, 0);

    tg_entity_t* paddle_enemy = tg_app_create_entity(app);
    paddle_enemy->transform->position = (tg_vector2_t){SCREEN_WIDTH - BORDERS_OFFSET - 64, SCREEN_HEIGHT / 2 - 48};
    tg_entity_add_component(paddle_enemy, (tg_component_t*)paddle_enemy_render);
    tg_entity_add_component(paddle_enemy, (tg_component_t*)paddle_enemy_collider);

    /* top wall */
    g_wall_top = tg_app_create_entity(app);
    g_wall_top->transform->position = (tg_vector2_t){0, 0};
    tg_entity_add_component(
        g_wall_top,
        (tg_component_t*)tg_component_box_collider_create(SCREEN_WIDTH, 1, 1)
    );

    /* bottom wall */
    g_wall_bottom = tg_app_create_entity(app);
    g_wall_bottom->transform->position = (tg_vector2_t){0, SCREEN_HEIGHT - 1};
    tg_entity_add_component(
        g_wall_bottom,
        (tg_component_t*)tg_component_box_collider_create(SCREEN_WIDTH, 1, 1)
    );

    /* left goal */
    g_goal_left = tg_app_create_entity(app);
    g_goal_left->transform->position = (tg_vector2_t){-8, 0};
    tg_entity_add_component(
        g_goal_left,
        (tg_component_t*)tg_component_box_collider_create(8, SCREEN_HEIGHT, 1)
    );

    /* right goal */
    g_goal_right = tg_app_create_entity(app);
    g_goal_right->transform->position = (tg_vector2_t){SCREEN_WIDTH, 0};
    tg_entity_add_component(
        g_goal_right,
        (tg_component_t*)tg_component_box_collider_create(8, SCREEN_HEIGHT, 1)
    );

    tg_log("TinyGame initialized!\n");
    tg_app_run(app);
    tg_app_cleanup(app);
    return 0;
}

