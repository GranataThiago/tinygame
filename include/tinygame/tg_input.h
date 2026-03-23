#pragma once

#define TG_MAX_KEYS 256

typedef struct tg_input {
    int keys_down[TG_MAX_KEYS];
    int keys_pressed[TG_MAX_KEYS];
    int keys_released[TG_MAX_KEYS];
} tg_input_t;

int tg_input_is_key_down(tg_input_t* input, int key);
int tg_input_is_key_pressed(tg_input_t* input, int key);
int tg_input_is_key_released(tg_input_t* input, int key);