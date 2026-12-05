#pragma once
#include "config.h"

namespace game {

struct State {
  core::Window window;
  core::Renderer renderer;
  core::Camera game_camera;
  core::FrameController fc;

  State(const Config& config)
    :
      window(config.window.width, config.window.height, config.window.title),
      renderer(),
      game_camera(config.camera.pos, config.camera.specs),
      fc(config.fps)
  {}
};

}
