#include "map_renderer.h"


namespace game {

MapRenderer::MapRenderer() {
  m_ss = std::make_unique<core::SpriteSheet>("./assets/sprites.png", 1, 1);
}

MapRenderer::~MapRenderer() {
}

void MapRenderer::render(core::Renderer& renderer) {
  i32 w, h, b;
  w = h = b = 3;

  // Extracts the index using 3d position
  auto get_index = [&](i32 y, i32 z, i32 x) {
    return y * (b * w) + z * w + x;
  };

  // y, z, x
  std::vector<i32> map(w * b * h, 1);

  glm::vec2 size = { 100, 100 };
  m_ss->bind();

  for (i32 y = 0; y < h; y++) {
    for (i32 z = 0; z < b; z++) {
      for (i32 x = 0; x < w; x++) {

        f32 rx = x * size.x / 2.0 - z * size.x / 2.0;
        f32 ry = x * size.y / 4.0 + z * size.y / 4.0 - y * size.y / 2.0;

        if (map[get_index(y, z, x)]) {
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
}

}
