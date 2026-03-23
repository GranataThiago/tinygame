#include "SDL2/SDL.h"
#include "tinygame/tg_window.h"
#include "tinygame/tg_platform.h"
#include "assert.h"

struct tg_renderer_t {
    SDL_Renderer* handle;
};

struct tg_window_t {
    SDL_Window* handle;
    int width;
    int height;
};

tg_platform_t* tg_platform_init() {
    if(SDL_Init(SDL_INIT_VIDEO) < 0) {
        return NULL;
    }

    tg_platform_t* platform = malloc(sizeof(tg_platform_t));
    if(platform == NULL) {
        SDL_Quit();
        return NULL;
    }

    platform->window = NULL;
    platform->renderer = NULL;
    platform->is_initialized = 1;

    return platform;
}

int tg_platform_create_window(tg_platform_t* platform, const char* window_title, const int SCREEN_WIDTH, const int SCREEN_HEIGHT){
    assert(platform != NULL);
    assert(platform->is_initialized);   

    tg_window_t* window = malloc(sizeof(tg_window_t));
    if(window == NULL) {
        return -1;
    }

    window->handle = SDL_CreateWindow(window_title, SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED, SCREEN_WIDTH, SCREEN_HEIGHT, SDL_WINDOW_SHOWN);
    window->width = SCREEN_WIDTH;
    window->height = SCREEN_HEIGHT;

    if(window->handle == NULL) {
        free(window);
        return -1;
    }

    platform->window = window;

    return 0;
}

int tg_platform_create_renderer(tg_platform_t* platform) {
    assert(platform != NULL);
    assert(platform->is_initialized);
    assert(platform->window != NULL);

    tg_renderer_t* renderer = malloc(sizeof(tg_renderer_t));
    if (!renderer) {
        return -1;
    }

    renderer->handle = SDL_CreateRenderer(platform->window->handle, -1, SDL_RENDERER_ACCELERATED);
    if (!renderer->handle) {
        free(renderer);
        return -1;
    }

    platform->renderer = renderer;

    return 0;
}

int tg_platform_poll_events(tg_platform_t* platform, tg_event_t* out_event) {
    SDL_Event sdl_event;
    while(SDL_PollEvent(&sdl_event)) {
        tg_event_t event;
        switch(sdl_event.type) {
            case SDL_QUIT:
                event.type = TG_EVENT_QUIT;
                break;
            case SDL_KEYDOWN:
                event.type = TG_EVENT_KEYDOWN;
                event.key.keycode = sdl_event.key.keysym.sym;
                break;
            case SDL_KEYUP:
                event.type = TG_EVENT_KEYUP;
                event.key.keycode = sdl_event.key.keysym.sym;
                break;
            case SDL_MOUSEBUTTONDOWN:
                event.type = TG_EVENT_MOUSEBUTTONDOWN;
                event.mouse_button.button = sdl_event.button.button;
                event.mouse_button.x = sdl_event.button.x;
                event.mouse_button.y = sdl_event.button.y;
                break;
            case SDL_MOUSEBUTTONUP:
                event.type = TG_EVENT_MOUSEBUTTONUP;
                event.mouse_button.button = sdl_event.button.button;
                event.mouse_button.x = sdl_event.button.x;
                event.mouse_button.y = sdl_event.button.y;
                break;
            case SDL_MOUSEMOTION:
                event.type = TG_EVENT_MOUSEMOTION;
                event.mouse_motion.x = sdl_event.motion.x;
                event.mouse_motion.y = sdl_event.motion.y;
                event.mouse_motion.xrel = sdl_event.motion.xrel;
                event.mouse_motion.yrel = sdl_event.motion.yrel;
                break;
            default:
                continue; 
        }
        *out_event = event;
        return 1;
    }
    return 0;
}

void tg_platform_cleanup(tg_platform_t* platform) {
    if(platform == NULL) {
        return;
    }

    if(platform->renderer != NULL) {
        SDL_DestroyRenderer(platform->renderer->handle);
        free(platform->renderer);
    }

    if(platform->window != NULL) {
        SDL_DestroyWindow(platform->window->handle);
        free(platform->window);
    }

    SDL_Quit();
    free(platform);
}