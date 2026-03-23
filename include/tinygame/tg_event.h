#pragma once

typedef enum tg_event_type_t {
    TG_EVENT_NONE,
    TG_EVENT_QUIT,
    TG_EVENT_KEYDOWN,
    TG_EVENT_KEYUP,
    TG_EVENT_MOUSEBUTTONDOWN,
    TG_EVENT_MOUSEBUTTONUP,
    TG_EVENT_MOUSEMOTION
} tg_event_type_t;

typedef struct tg_event_t {
    tg_event_type_t type;
    union {
        struct {
            int keycode;
        } key;
        struct {
            int button;
            int x;
            int y;
        } mouse_button;
        struct {
            int x;
            int y;
            int xrel;
            int yrel;
        } mouse_motion;
    };
} tg_event_t;