#include "tinygame/tg_app.h"
#include "tinygame/tg_event.h"
#include "tinygame/tg_logger.h"
#include "tinygame/components/tg_component_box_collider.h"
#include "tinygame/tg_collision.h"

tg_app_t* tg_app_init(const char* title, int width, int height) {
    srand(time(NULL));
    tg_app_t* app = malloc(sizeof(tg_app_t));
    if(app == NULL) {
        return NULL;
    }

    app->platform = tg_platform_init();
    if(app->platform == NULL) {
        free(app);
        return NULL;
    }

    if(tg_platform_create_window(app->platform, title, width, height) < 0) {
        tg_platform_cleanup(app->platform);
        free(app);
        return NULL;
    }

    if(tg_platform_create_renderer(app->platform) < 0) {
        tg_platform_cleanup(app->platform);
        free(app);
        return NULL;
    }

    app->entity_capacity = 8;
    app->entities = calloc(app->entity_capacity, sizeof(tg_entity_t*)); 
    if(app->entities == NULL) {
        tg_platform_cleanup(app->platform);
        free(app);
        return NULL;
    }

    app->is_running = 1;
    return app;
}

tg_entity_t* tg_app_create_entity(tg_app_t* app) {
    tg_entity_t* entity = calloc(1, sizeof(tg_entity_t));
    if (entity == NULL) {
        return NULL;
    }
    entity->transform = malloc(sizeof(tg_transform_t));
    entity->transform->position = (tg_vector2_t){0, 0};
    entity->transform->scale = (tg_vector2_t){1, 1};
    entity->transform->rotation = 0;
    entity->component_count = 0;
    entity->is_active = 1;
    for (size_t i = 0; i < TG_MAX_COMPONENTS; i++) {
        entity->components[i] = NULL;
    }

    for (size_t i = 0; i < TG_MAX_COMPONENT_TYPES; i++) {
        entity->component_map[i] = NULL;
    }
    if(!tg_app_add_entity(app, entity)) {
        free(entity);
        return NULL;
    }
    tg_log("Entity created! Total entities: %zu\n", app->entity_count);
    return entity;
}

int tg_app_add_entity(tg_app_t* app, tg_entity_t* entity) {
    if(app->entity_count >= app->entity_capacity) {
        size_t new_capacity = app->entity_capacity == 0 ? 8 : app->entity_capacity * 2;
        tg_entity_t** new_entities = realloc(app->entities, new_capacity * sizeof(tg_entity_t*));
        if (new_entities == NULL) {
            return 0;
        }
        app->entities = new_entities;
        app->entity_capacity = new_capacity;
    }
    app->entities[app->entity_count++] = entity;
    return 1;
}

void tg_app_run(tg_app_t* app) {
    while(app->is_running) {
        tg_input_begin_frame(&app->input);
        tg_app_handle_events(app);
        tg_app_update(app, 1.0f / 60.0f);
        tg_app_physics_update(app, 1.0f / 60.0f);
        tg_app_render(app);
    }
}

void tg_input_begin_frame(tg_input_t* input) {
    for (int i = 0; i < TG_MAX_KEYS; i++) {
        input->keys_pressed[i] = 0;
        input->keys_released[i] = 0;
    }
}

void tg_app_update(tg_app_t* app, float dt) {
    for(size_t i = 0; i < app->entity_count; i++) {
        tg_entity_t* entity = app->entities[i];
        if(entity->is_active) {
            for(size_t j = 0; j < entity->component_count; j++) {
                tg_component_t* component = entity->components[j];
                if(component->is_active && component->update) {
                    component->update(app, component, entity, dt);
                }
            }
        }
    }
}

void tg_app_physics_update(tg_app_t* app, float dt) {
    (void)dt;

    if (!app) {
        return;
    }

    for (size_t i = 0; i < app->entity_count; i++) {
        tg_entity_t* entity = app->entities[i];
        if (!entity || !entity->is_active) {
            continue;
        }

        tg_component_box_collider_t* colliderA =
            (tg_component_box_collider_t*)tg_entity_get_component(entity, TG_COMPONENT_BOX_COLLIDER);

        if (!colliderA || !colliderA->base.is_active) {
            continue;
        }

        for (size_t k = i + 1; k < app->entity_count; k++) {
            tg_entity_t* other_entity = app->entities[k];
            if (!other_entity || !other_entity->is_active) {
                continue;
            }

            tg_component_box_collider_t* colliderB =
                (tg_component_box_collider_t*)tg_entity_get_component(other_entity, TG_COMPONENT_BOX_COLLIDER);

            if (!colliderB || !colliderB->base.is_active) {
                continue;
            }

            if (tg_aabb_check(
                entity->transform->position,
                colliderA->width,
                colliderA->height,
                other_entity->transform->position,
                colliderB->width,
                colliderB->height
            )) {
                tg_log("Collision detected between entities at positions (%.2f, %.2f) and (%.2f, %.2f)\n",
                    entity->transform->position.x, entity->transform->position.y,
                    other_entity->transform->position.x, other_entity->transform->position.y);
                tg_resolve_aabb(entity, colliderA, other_entity, colliderB);
                if (colliderA->on_collision) {
                    colliderA->on_collision(app, entity, other_entity);
                }

                if (colliderB->on_collision) {
                    colliderB->on_collision(app, other_entity, entity);
                }
            }
        }
    }
}

void tg_app_render(tg_app_t* app) {
    tg_renderer_t* renderer = app->platform->renderer;
    tg_renderer_set_draw_color(renderer, 0, 0, 0, 255);
    tg_renderer_clear(renderer);
    for(size_t i = 0; i < app->entity_count; i++) {
        tg_entity_t* entity = app->entities[i];
        if(entity->is_active) {
            for(size_t j = 0; j < entity->component_count; j++) {
                tg_component_t* component = entity->components[j];
                if(component->is_active && component->render) {
                    component->render(renderer, component, entity);
                }
            }
        }
    }
    tg_renderer_present(renderer);
}

void tg_app_handle_events(tg_app_t* app) {
    tg_event_t event;
    while(tg_platform_poll_events(app->platform, &event)) {
        switch(event.type) {
            case TG_EVENT_QUIT:
                app->is_running = 0;
                break;
            case TG_EVENT_KEYDOWN:
                int key = (unsigned char)event.key.keycode;
                if (key >= 0 && key < TG_MAX_KEYS) {
                    if (!app->input.keys_down[key]) {
                        app->input.keys_pressed[key] = 1;
                    }
                    app->input.keys_down[key] = 1;
                }
                if(event.key.keycode == '\x1B') {
                    app->is_running = 0;
                }
                break;
            case TG_EVENT_KEYUP:
                key = (unsigned char)event.key.keycode;

                if (key >= 0 && key < TG_MAX_KEYS) {
                    app->input.keys_down[key] = 0;
                    app->input.keys_released[key] = 1;
                }
                break;
            default:
                break;
        }
    }
}

void tg_app_cleanup(tg_app_t* app) {
    tg_platform_cleanup(app->platform);
    free(app);
}