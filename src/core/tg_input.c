#include "tinygame/tg_input.h"

int tg_input_is_key_down(tg_input_t* input, int key) {
    if (key < 0 || key >= TG_MAX_KEYS) {
        return 0;
    }
    return input->keys_down[key];
}

int tg_input_is_key_pressed(tg_input_t* input, int key) {
    if (key < 0 || key >= TG_MAX_KEYS) {
        return 0;
    }
    return input->keys_pressed[key];
}

int tg_input_is_key_released(tg_input_t* input, int key) {
    if (key < 0 || key >= TG_MAX_KEYS) {
        return 0;
    }
    return input->keys_released[key];
}