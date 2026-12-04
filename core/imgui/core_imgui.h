#pragma once

#include "common.h"

namespace core {

void imgui_create(SDL_Window* sdl_window, SDL_GLContext gl_context);
void imgui_destroy();
void imgui_handle_event(SDL_Event* event);
void imgui_begin_frame();
void imgui_end_frame();

} // namespace core
