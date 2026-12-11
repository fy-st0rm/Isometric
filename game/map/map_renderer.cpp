#include "map_renderer.h"

namespace game {

MapRenderer::MapRenderer() {
  m_ss = std::make_unique<core::SpriteSheet>("./assets/sprites.png", 1, 1);
}

MapRenderer::~MapRenderer() {
}

void MapRenderer::render(core::Renderer& renderer) {
  i32 row = 3;
  i32 col = 3;
  i32 map[3][3] = {
    { 1, 1, 1 },
    { 1, 1, 1 },
    { 1, 1, 1 },
  };

  glm::vec2 size = { 100, 100 };
  m_ss->bind();

  for (i32 y = 0; y < row; y++) {
    for (i32 x = 0; x < col; x++) {

      f32 rx = x * size.x / 2.0 - y * size.x / 2.0;
      f32 ry = x * size.y / 4.0 + y * size.y / 4.0;

      renderer.push_quad({
        {rx,ry,0},
        size,
        glm::mat4(1),
        m_ss->get_texture(),
        m_ss->extract_frame(0, 0),
        {1,1,1,1}
      });

    }
  }
}

}
