#pragma once
#include "core.h"

namespace game {

struct WindowConfig {
  const char* title;
  i32 width;
  i32 height;
};

struct CameraConfig {
  glm::vec3 pos;
  core::OrthoCameraSpecs specs;
};

struct Config {
  WindowConfig window;
  CameraConfig camera;
  i32 fps;
};

}
