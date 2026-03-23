#include "tinygame/components/tg_component_render.h"
#include "tinygame/tg_renderer.h"
#include "tinygame/tg_platform.h"
#include "tinygame/tg_logger.h"

tg_component_render_t* tg_component_render_create(tg_render_mode_t mode, int width, int height){
    tg_component_render_t* render = malloc(sizeof(tg_component_render_t));
    render->base.type = TG_COMPONENT_RENDER;
    render->base.start = tg_component_render_start;
    render->base.update = tg_component_render_update;
    render->base.render = tg_component_render_render;
    render->base.handle_event = tg_component_render_handle_event;
    render->base.destroy = tg_component_render_destroy;
    render->base.is_active = 1;
    render->mode = mode;
    render->width = width;
    render->height = height;
    if(mode == TG_RENDER_MODE_RECT) {
        render->rect.r = 255;
        render->rect.g = 255;
        render->rect.b = 255;
        render->rect.a = 255;
    }
    return render;
}

static void tg_component_render_start(tg_component_t* self, tg_entity_t* entity){
}

static void tg_component_render_update(tg_app_t* app, tg_component_t* self, tg_entity_t* entity, float dt){
    // Update render state here
}

static void tg_component_render_render(tg_renderer_t* renderer, tg_component_t* self, tg_entity_t* entity){
    tg_component_render_t* render = (tg_component_render_t*)self;
    // Render the entity based on the render mode
    if (render->mode == TG_RENDER_MODE_RECT) {
        tg_renderer_set_draw_color(renderer, render->rect.r, render->rect.g, render->rect.b, render->rect.a);
        tg_rect_t rect = { entity->transform->position.x, entity->transform->position.y, render->width, render->height };
        tg_renderer_fill_rect(renderer, &rect);
    } else if (render->mode == TG_RENDER_MODE_TEXTURE) {
        // Render a texture using render->width and render->height
    }
}

static void tg_component_render_handle_event(tg_component_t* self, tg_entity_t* entity, tg_event_t* event){
    // Handle events related to the render here
}

static void tg_component_render_destroy(tg_component_t* self, tg_entity_t* entity){
    free(self);
}