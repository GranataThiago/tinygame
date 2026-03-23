#include "tinygame/tg_entity.h"
#include "tinygame/tg_logger.h"
int tg_entity_add_component(tg_entity_t* entity, tg_component_t* component) {
    if (!entity || !component) {
        return 0;
    }

    if (entity->component_count >= TG_MAX_COMPONENTS) {
        return 0;
    }

    if (component->type >= TG_MAX_COMPONENT_TYPES) {
        return 0;
    }

    if (entity->component_map[component->type] != NULL) {
        return 0;
    }

    entity->components[entity->component_count++] = component;
    entity->component_map[component->type] = component;
    return 1;
}

void tg_entity_remove_component(tg_entity_t* entity, tg_component_type_t type) {
    for (size_t i = 0; i < entity->component_count; i++) {
        if (entity->components[i]->type == type) {
            entity->components[i]->destroy(entity->components[i], entity);
            for (size_t j = i; j < entity->component_count - 1; j++) {
                entity->components[j] = entity->components[j + 1];
            }
            entity->component_count--;
            break;
        }
    }
}

tg_component_t* tg_entity_get_component(tg_entity_t* entity, tg_component_type_t type) {
    if (!entity) {
        return NULL;
    }

    if (type >= TG_MAX_COMPONENT_TYPES) {
        return NULL;
    }

    return entity->component_map[type];
}

void tg_entity_destroy(tg_entity_t* entity) {
    for (size_t i = 0; i < entity->component_count; i++) {
        entity->components[i]->destroy(entity->components[i], entity);
    }
    free(entity->components);
    free(entity);
}