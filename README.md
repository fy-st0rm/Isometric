# Game9

A small isometric rendering project. **Currently in the building phase.**

![screenshot](ss/ss1.png)

## Requirements

- `g++` (C++23)
- OpenGL / GLU dev libs (Linux: `libgl-dev libglu1-mesa-dev`)

SDL2, GLM, glad, imgui, stb, json are vendored in `vendors/`.

## Build

Bootstrap the build tool, then build:

```sh
g++ -o cbuild cbuild.cpp
./cbuild        # show usage
./cbuild all    # builds vendor, core, game
```

Build targets: `vendors`, `core`, `game`, `all`.

## Run

```sh
./bin/game
```