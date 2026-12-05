#include "core.h"
#include "config.h"
#include "state.h"

#define WIN_WIDTH 800
#define WIN_HEIGHT 600

int main(int argc, char** argv) {
  // Global game settings
  game::Config config = {
    .window = {
      .title  = "Game9",
      .width  = WIN_WIDTH,
      .height = WIN_HEIGHT,
    },
    .camera = {
      .pos = glm::vec3(0, 0, 0),
      .specs = {
        .left   = -(f32)WIN_WIDTH / 2.0f,
        .right  =  (f32)WIN_WIDTH / 2.0f,
        .top    = -(f32)WIN_HEIGHT  / 2.0f,
        .bottom =  (f32)WIN_HEIGHT  / 2.0f,
        .near   = -1.0f,
        .far    = 1000.0f,
      }
    },
    .fps = 60,
  };

  // Global game state
  game::State state(config);

  core::Shader shader("./shaders/color.vert", "./shaders/color.frag", core::ShaderLoadType::FromFile);

  i32 samplers[MAX_TEXTURE_SAMPLES];
  for (i32 i = 0; i < MAX_TEXTURE_SAMPLES; i++)
    samplers[i] = i;

  shader.bind();
  shader.set_arrayi("textures", samplers, MAX_TEXTURE_SAMPLES);

  // Main loop
  while (state.window.is_running()) {
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
      if (event.type == SDL_QUIT) {
        state.window.close();
      }

      state.game_camera.recalculate_view_proj();
      glm::mat4 vp = state.game_camera.get_view_proj();

      state.renderer.clear({0.5,0.5,0.5,1});
      state.renderer.start();

      state.renderer.begin_pass({100,100},{800,600});
      state.renderer.clear({1,0,0,1});

      shader.bind();
      shader.set_mat4f("mvp", vp, false);

      state.renderer.push_quad({
        {0,0,0},
        {100,100},
        glm::mat4(1),
        &state.renderer.white_texture(),
        {0,0,1,1},
        {0,1,1,1}
      });
      state.renderer.end_pass();

      state.renderer.commit({800, 600});

      state.window.swap();
    }
  }

  return 0;
}
