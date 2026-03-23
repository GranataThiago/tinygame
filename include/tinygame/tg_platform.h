#pragma once
#include "tg_event.h"
#include "tg_renderer.h"
#include "tg_window.h"

typedef struct tg_platform_t {
    tg_window_t* window;
    tg_renderer_t* renderer;
    uint8_t is_initialized;
}tg_platform_t;

tg_platform_t* tg_platform_init();
int tg_platform_create_window(tg_platform_t* platform, const char* window_title, const int SCREEN_WIDTH, const int SCREEN_HEIGHT);
int tg_platform_create_renderer(tg_platform_t* platform);

int tg_platform_poll_events(tg_platform_t* platform, tg_event_t* out_event);
void tg_platform_cleanup(tg_platform_t* platform);
