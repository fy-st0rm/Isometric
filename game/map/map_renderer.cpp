#include "map_renderer.h"


namespace game {

MapRenderer::MapRenderer() {
  m_ss = std::make_unique<core::SpriteSheet>("./assets/sprites.png", 1, 1);
  m_map = std::make_unique<Map<i32>>(3, 3, 3);

  // Layer 0
  m_map->set_tile(1, {0, 0, 0});
  m_map->set_tile(1, {0, 0, 1});
  m_map->set_tile(1, {0, 0, 2});

  m_map->set_tile(1, {1, 0, 0});
  m_map->set_tile(1, {1, 0, 1});
  m_map->set_tile(1, {1, 0, 2});

  m_map->set_tile(1, {2, 0, 0});
  m_map->set_tile(1, {2, 0, 1});
  m_map->set_tile(1, {2, 0, 2});

  // Layer 1
  m_map->set_tile(1, {0, 1, 0});
  m_map->set_tile(1, {0, 1, 1});
  m_map->set_tile(1, {0, 1, 2});

  m_map->set_tile(1, {1, 1, 0});
  m_map->set_tile(1, {1, 1, 1});
  // m_map->set_tile(1, {1, 1, 2});

  m_map->set_tile(1, {2, 1, 0});
  // m_map->set_tile(1, {2, 1, 1});
  // m_map->set_tile(1, {2, 1, 2});

  // Layer 2
  m_map->set_tile(1, {0, 2, 0});
  m_map->set_tile(1, {0, 2, 1});
  //m_map->set_tile(1, {0, 2, 2});

  m_map->set_tile(1, {1, 2, 0});
  //m_map->set_tile(1, {1, 2, 1});
  //m_map->set_tile(1, {1, 2, 2});

  //m_map->set_tile(1, {2, 2, 0});
  //m_map->set_tile(1, {2, 2, 1});
  //m_map->set_tile(1, {2, 2, 2});
}

MapRenderer::~MapRenderer() {
}

void MapRenderer::render(core::Renderer& renderer) {
  glm::vec2 size = { 100, 100 };
  m_ss->bind();

  for (i32 y = 0; y < m_map->height(); y++) {
    for (i32 z = 0; z < m_map->breadth(); z++) {
      for (i32 x = 0; x < m_map->width(); x++) {

        f32 rx = x * size.x / 2.0 - z * size.x / 2.0;
        f32 ry = x * size.y / 4.0 + z * size.y / 4.0 - y * size.y / 2.0;

        if (m_map->get_tile({x, y, z})) {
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
