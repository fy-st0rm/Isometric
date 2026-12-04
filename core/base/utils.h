#pragma once

#include "common.h"

namespace core {

// Gives the size of opengl types
size_t sizeof_gl_type(GLenum gl_type);

// Flips the sdl surface
void flip_surface(SDL_Surface* surface);

// Gives the color format of a surface
u32 get_color_format(SDL_Surface* surface);

// Packing the sdl surface
// reference: https://discourse.libsdl.org/t/sdl-ttf-2-0-18-surface-to-opengl-texture-not-consistent-with-ttf-2-0-15/34529/5
void pack_surface(SDL_Surface* surface);

glm::vec2 pixel_to_gl_coords(glm::vec2 pos, u32 WIN_WIDTH, u32 WIN_HEIGHT);
glm::vec2 dp_to_dgl_coords(glm::vec2 dp, u32 WIN_WIDTH, u32 WIN_HEIGHT);
glm::vec2 gl_to_pixel_coords(glm::vec2 pos, u32 WIN_WIDTH, u32 WIN_HEIGHT);
glm::vec2 dgl_to_dp_coords(glm::vec2 dp, u32 WIN_WIDTH, u32 WIN_HEIGHT);

// This function will map the mouse position from src_size plane to the
// dest_size plane.
// NOTE(slok): The mapped position has mouse position (0,0) at bottom left
glm::vec2 map_mouse_coords(glm::vec2 mp, glm::vec2 src_size, glm::vec2 dest_size);

// Random
#define rand_init(seed) srand(seed)
#define rand_range(l, u) rand() % (u - l + 1) + l

} // namespace core
