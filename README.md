**tinygame** is an abstraction over SDL to make creating games in C easier. 

It provides utilities for:
- [X] window creation
- [X] game loop management
- [X] entity and component management
- [X] input handling
- [X] basic collision detection
- [] memory helpers

This project was built as part of the [boot.dev](https://www.boot.dev/courses/build-personal-project-1) curriculum, with a target scope of 20–40 hours. As a result, some design decisions intentionally favor simplicity over flexibility.

## Quick-start

```bash
make build GAME=${YOUR_GAME}
make run GAME=${YOUR_GAME}
```

## Design Constraints

To keep the implementation simple:

- Every entity has a transform
- Entities can have up to 32 components
- The engine uses a simple AABB-based collision system

## Architecture Overview

- `include/tinygame/` → public API of the library  
- `src/core/` → runtime systems (app initialization, game loop, window, input, events)  
- `src/assets/` → asset loading and management  
- `src/world/` → entity-related systems and world logic  
- `src/utils/` → generic utilities (logger, math, strings, etc.)

## Missing Features / Roadmap

Some features are intentionally left out or simplified and could be improved in the future:

- More robust event system
- Improved asset management
- Texture-based sprite rendering
- GUI system
- Audio support
- Memory utilities (pools, arenas, etc.)
- Improved collision system:
  - Currently only AABB detection is implemented
  - No built-in collision response
  - No collision metadata (normals, penetration, etc.)

## Example

```c
tg_app_t* app = tg_app_init(WINDOW_TITLE, SCREEN_WIDTH, SCREEN_HEIGHT);
if (!app) {
    tg_log("Failed to initialize application\n");
    return 1;
}

tg_component_render_t* paddle_player_render = tg_component_render_create(TG_RENDER_MODE_RECT, 64, 96);
tg_component_box_collider_t* paddle_player_collider = tg_component_box_collider_create(64, 96, 0);
pong_controller_t* paddle_player_controller = pong_controller_create('w', 's', 3);

tg_entity_t* paddle_player = tg_app_create_entity(app);
paddle_player->transform->position = (tg_vector2_t){BORDERS_OFFSET, SCREEN_HEIGHT / 2 - 48};
tg_entity_add_component(paddle_player, (tg_component_t*)paddle_player_controller);
tg_entity_add_component(paddle_player, (tg_component_t*)paddle_player_render);
tg_entity_add_component(paddle_player, (tg_component_t*)paddle_player_collider);

tg_log("TinyGame initialized!\n");
tg_app_run(app);
tg_app_cleanup(app);
```

A more complete example can be found in `games/sandbox`.