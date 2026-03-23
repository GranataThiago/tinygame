**tinygame** is an abstraction over SDL to make creating games in C easier. Provides a set of utilities to handle windows, game loop, entities and memory.

This is a project created for [boot.dev](https://www.boot.dev/courses/build-personal-project-1), so a few things were considerably simplified to fit into the 20-40 hours suggested mark. 
For example:
Entities will always have a transform.
Entities will have at most 32 components.

# Architecture Overview

``include/tinygame/`` contains the public API of the library. 

``src/core/`` it's the library runtime. Here we can found app initialization, game loop, windows, inputs, events, etc.

``src/assets/`` loading and managing assets.

``src/world/`` things that exist in the world or help entities exist in the world.

`src/utils/` a generic set of utils, logger, math, strings, etc.