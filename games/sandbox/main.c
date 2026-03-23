#include <stdio.h>
#include "tinygame/tg_app.h"
#include "tinygame/tg_logger.h"
#include "tinygame/tg_entity.h"
#include "tinygame/components/tg_component_render.h"
#include "components/pong_controller.h"

const char* WINDOW_TITLE = "Pong";
const int SCREEN_WIDTH = 800;
const int SCREEN_HEIGHT = 600;
const int BORDERS_OFFSET = 40;

int main(int argc, char* argv[]) {
    tg_app_t* app = tg_app_init(WINDOW_TITLE, SCREEN_WIDTH, SCREEN_HEIGHT);
    if (!app) {
        tg_log("Failed to initialize application\n");
        return 1;
    }

    tg_component_render_t* ball_render = tg_component_render_create(TG_RENDER_MODE_RECT, 16, 16);
    tg_entity_t* ball = tg_app_create_entity(app);
    ball->transform->position = (tg_vector2_t){SCREEN_WIDTH / 2 - 8, SCREEN_HEIGHT / 2 - 8};
    tg_entity_add_component(ball, (tg_component_t*)ball_render);

    tg_component_render_t* paddle_player_render = tg_component_render_create(TG_RENDER_MODE_RECT, 64, 64);
    pong_controller_t* paddle_player_controller = pong_controller_create('w', 's', 3);
    tg_entity_t* paddle_player = tg_app_create_entity(app);
    paddle_player->transform->position = (tg_vector2_t){BORDERS_OFFSET, SCREEN_HEIGHT / 2 - 32};
    tg_entity_add_component(paddle_player, (tg_component_t*)paddle_player_controller);
    tg_entity_add_component(paddle_player, (tg_component_t*)paddle_player_render);

    tg_component_render_t* paddle_enemy_render = tg_component_render_create(TG_RENDER_MODE_RECT, 64, 64);
    tg_entity_t* paddle_enemy = tg_app_create_entity(app);
    paddle_enemy->transform->position = (tg_vector2_t){SCREEN_WIDTH - BORDERS_OFFSET - 64, SCREEN_HEIGHT / 2 - 32};
    tg_entity_add_component(paddle_enemy, (tg_component_t*)paddle_enemy_render);

    tg_log("TinyGame initialized!\n");
    tg_app_run(app);
    tg_app_cleanup(app);
    return 0;
}