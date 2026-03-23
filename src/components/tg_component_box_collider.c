#include "tinygame/components/tg_component_box_collider.h"

tg_component_box_collider_t* tg_component_box_collider_create(int width, int height, uint8_t is_trigger) {
    tg_component_box_collider_t* collider = malloc(sizeof(tg_component_box_collider_t));
    collider->base.type = TG_COMPONENT_BOX_COLLIDER;
    collider->base.start = NULL;
    collider->base.update = NULL;
    collider->base.render = NULL;
    collider->base.handle_event = tg_component_box_collider_handle_event;
    collider->base.destroy = NULL;
    collider->base.is_active = 1;
    collider->width = width;
    collider->height = height;
    collider->is_trigger = is_trigger;
    collider->on_collision = NULL;
    return collider;
}

static void tg_component_box_collider_handle_event(tg_component_t* self, tg_entity_t* entity, tg_event_t* event){

}
